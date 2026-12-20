#include "sqlite_store.hpp"

#include <charconv>
#include <cstdint>
#include <cstdlib>
#include <print>
#include <string_view>

namespace {

using reference::Database;

using reference::Statement;

using reference::Transaction;

[[nodiscard]] std::int64_t quantity(std::string_view text)
{
    std::int64_t value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() || value <= 0 || value > 1000000) {
        throw std::runtime_error("Invalid quantity");
    }
    return value;
}

void prepareProducer(Database& db)
{
    db.execute("CREATE TABLE IF NOT EXISTS requests(id TEXT PRIMARY KEY, amount INTEGER NOT NULL);"
               "CREATE TABLE IF NOT EXISTS outbox(id TEXT PRIMARY KEY, amount INTEGER NOT NULL,"
               " delivered INTEGER NOT NULL DEFAULT 0)");
}

void prepareConsumer(Database& db)
{
    db.execute("CREATE TABLE IF NOT EXISTS inbox(id TEXT PRIMARY KEY, amount INTEGER NOT NULL);"
               "CREATE TABLE IF NOT EXISTS effect(id TEXT PRIMARY KEY, amount INTEGER NOT NULL)");
}

[[nodiscard]] bool matches(Database& db, const char* sql, std::string_view id, std::int64_t amount)
{
    Statement find{db, sql};
    find.bind(1, id);
    if (!find.next()) {
        return false;
    }
    if (find.integer(0) != amount) {
        throw std::runtime_error("Idempotency key conflicts with existing payload");
    }
    return true;
}

void insert(Database& db, const char* sql, std::string_view id, std::int64_t amount)
{
    Statement write{db, sql};
    write.bind(1, id);
    write.bind(2, amount);
    write.finish();
}

enum class Fault {
    None,
    Rollback,
    Crash
};

void inject(Fault fault)
{
    if (fault == Fault::Crash) {
        std::_Exit(3);
    }
    if (fault == Fault::Rollback) {
        throw std::runtime_error("Injected transaction failure");
    }
}

void submit(Database& db, std::string_view id, std::int64_t amount, Fault fault)
{
    prepareProducer(db);
    Transaction transaction{db};
    if (!matches(db, "SELECT amount FROM requests WHERE id=?1", id, amount)) {
        insert(db, "INSERT INTO requests VALUES(?1,?2)", id, amount);
        inject(fault);
        insert(db, "INSERT INTO outbox(id,amount) VALUES(?1,?2)", id, amount);
    }
    transaction.commit();
}

void consume(Database& db, std::string_view id, std::int64_t amount, Fault fault)
{
    prepareConsumer(db);
    Transaction transaction{db};
    if (!matches(db, "SELECT amount FROM inbox WHERE id=?1", id, amount)) {
        insert(db, "INSERT INTO inbox VALUES(?1,?2)", id, amount);
        inject(fault);
        insert(db, "INSERT INTO effect VALUES(?1,?2)", id, amount);
    }
    transaction.commit();
}

}

int main(int argc, char** argv)
{
    try {
        if (argc < 3) {
            return 2;
        }
        const std::string_view command{argv[1]};
        Database db{argv[2]};
        if ((command == "submit" || command == "submit-fail" || command == "submit-crash" ||
                command == "consume" || command == "consume-fail" || command == "consume-crash" ||
                command == "consume-drop") &&
            argc == 5) {
            const std::string_view id{argv[3]};
            if (id.empty() || id.size() > 128) {
                return 2;
            }
            const auto amount = quantity(argv[4]);
            const auto fault = command.ends_with("-crash")  ? Fault::Crash
                               : command.ends_with("-fail") ? Fault::Rollback
                                                            : Fault::None;
            if (command.starts_with("submit")) {
                submit(db, id, amount, fault);
            } else {
                consume(db, id, amount, fault);
                if (command == "consume-drop") {
                    std::_Exit(3);
                }
            }
            return 0;
        }
        if (command == "ack" && argc == 4) {
            prepareProducer(db);
            Statement update{db, "UPDATE outbox SET delivered=1 WHERE id=?1"};
            update.bind(1, std::string_view{argv[3]});
            update.finish();
            if (sqlite3_changes(db.get()) != 1) {
                throw std::runtime_error("Unknown outbox event");
            }
            return 0;
        }
        return 2;
    } catch (const std::exception& error) {
        std::println(stderr, "{}", error.what());
        return 1;
    }
}
