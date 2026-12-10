"""Real subprocess, loopback HTTP and SQLite integration for reference systems."""
import argparse
import http.client
import json
import sqlite3
import subprocess
import tempfile
import threading
from contextlib import closing
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path


def call(program, command, db, *args, expected=0):
    result = subprocess.run([program, command, str(db), *map(str, args)],
                            capture_output=True, text=True, timeout=15)
    if result.returncode != expected:
        raise AssertionError((command, result.returncode, result.stderr))
    return result


def rows(db, sql):
    with closing(sqlite3.connect(db)) as connection:
        return connection.execute(sql).fetchall()


def distributed(program, root):
    producer, consumer = root / "producer.sqlite", root / "consumer.sqlite"
    call(program, "submit-fail", producer, "rollback", 5, expected=1)
    call(program, "submit-crash", producer, "crash", 5, expected=3)
    assert rows(producer, "SELECT * FROM requests") == []
    assert rows(producer, "SELECT * FROM outbox") == []

    class Handler(BaseHTTPRequestHandler):
        def do_POST(self):
            if self.path != "/submit":
                self.send_error(404)
                return
            length = int(self.headers["Content-Length"])
            if length > 1024:
                self.send_error(413)
                return
            data = json.loads(self.rfile.read(length))
            result = subprocess.run([program, "submit", str(producer),
                                     data["id"], str(data["amount"])],
                                    capture_output=True, timeout=15)
            if data.get("drop") and result.returncode == 0:
                self.close_connection = True
                return  # Simulate commit succeeded, response lost.
            self.send_response(200 if result.returncode == 0 else 409)
            self.send_header("Content-Length", "0")
            self.end_headers()

        def log_message(self, *args):
            pass

    with ThreadingHTTPServer(("127.0.0.1", 0), Handler) as server:
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()

        def submit(data):
            with closing(http.client.HTTPConnection("127.0.0.1", server.server_port,
                                                    timeout=20)) as connection:
                connection.request("POST", "/submit", json.dumps(data),
                                   {"Content-Type": "application/json"})
                return connection.getresponse().status

        try:
            try:
                submit({"id": "request1", "amount": 7, "drop": True})
                raise AssertionError("Expected lost response")
            except http.client.RemoteDisconnected:
                pass
            assert submit({"id": "request1", "amount": 7}) == 200
            assert submit({"id": "request1", "amount": 8}) == 409
        finally:
            server.shutdown()
            thread.join(timeout=5)
    assert rows(producer, "SELECT * FROM requests") == [("request1", 7)]
    pending = rows(producer, "SELECT id,amount FROM outbox WHERE delivered=0")
    assert pending == [("request1", 7)]
    event_id, amount = pending[0]
    call(program, "consume-fail", consumer, event_id, amount, expected=1)
    call(program, "consume-crash", consumer, event_id, amount, expected=3)
    assert rows(consumer, "SELECT * FROM inbox") == []
    assert rows(consumer, "SELECT * FROM effect") == []
    call(program, "consume-drop", consumer, event_id, amount, expected=3)
    # Process exited without acknowledgement: restart/replay the same durable event.
    assert rows(producer, "SELECT delivered FROM outbox") == [(0,)]
    call(program, "consume", consumer, event_id, amount)
    call(program, "consume", consumer, event_id, amount + 1, expected=1)
    call(program, "ack", producer, event_id)
    call(program, "ack", producer, event_id)
    call(program, "ack", producer, "unknown", expected=1)
    assert rows(consumer, "SELECT * FROM effect") == [("request1", 7)]
    assert rows(producer, "SELECT delivered FROM outbox") == [(1,)]
    print("Distributed: rollback, HTTP lost response, durable restart/replay, conflict and dedup verified")


def local_first(program, root):
    a, b = root / "a.sqlite", root / "b.sqlite"
    call(program, "edit", a, "a", 0, "offline a")
    call(program, "edit", b, "b", 0, "offline b")
    call(program, "edit", a, "b", 0, "wrong identity", expected=1)
    call(program, "merge", a, 0, "b", 0, "invalid clock", expected=1)
    ops_a = rows(a, "SELECT clock,replica,deleted,value FROM ops")
    ops_b = rows(b, "SELECT clock,replica,deleted,value FROM ops")
    for op in ops_a:
        call(program, "merge", b, *op)
    for op in ops_b:
        call(program, "merge", a, *op)
    query = "SELECT clock,replica,deleted,value FROM note"
    assert rows(a, query) == rows(b, query) == [(1, "b", 0, "offline b")]
    call(program, "edit", a, "a", 1, "")
    tombstone = rows(a, query)[0]
    assert tombstone == (2, "a", 1, "")
    call(program, "merge", b, *tombstone)
    for op in ops_a + ops_b:
        call(program, "merge", a, *op)
        call(program, "merge", b, *op)
    call(program, "merge", b, *tombstone)
    assert rows(a, query) == rows(b, query) == [tombstone]
    assert rows(a, "SELECT COUNT(*) FROM ops") == rows(b, "SELECT COUNT(*) FROM ops") == [(3,)]
    call(program, "merge", b, 2, "a", 0, "corrupt", expected=1)
    assert rows(b, query) == [tombstone]
    call(program, "edit", b, "b", 0, "intentional restore")
    restored = rows(b, query)[0]
    assert restored == (3, "b", 0, "intentional restore")
    call(program, "merge", a, *restored)
    assert rows(a, query) == rows(b, query) == [restored]
    print("Local-first: offline edits, convergence, durable replay, tombstones and intentional restore verified")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("distributed")
    parser.add_argument("local_first")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        distributed(args.distributed, root)
        local_first(args.local_first, root)
