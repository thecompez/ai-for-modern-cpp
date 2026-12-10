#include "sqlite_store.hpp"

#include <charconv>
#include <cstdint>
#include <print>
#include <string_view>

namespace {

using reference::Database;

using reference::Statement;

using reference::Transaction;

struct Operation final {
    std::int64_t clock{};
    std::string_view replica;
    bool deleted{};
    std::string_view value;
};

void prepare(Database& db)
{
    db.execute("CREATE TABLE IF NOT EXISTS ops(clock INTEGER NOT NULL, replica TEXT NOT NULL,"
               " deleted INTEGER NOT NULL, value TEXT NOT NULL, PRIMARY KEY(clock,replica));"
               "CREATE TABLE IF NOT EXISTS note(singleton INTEGER PRIMARY KEY CHECK(singleton=1),"
               " clock INTEGER NOT NULL, replica TEXT NOT NULL, deleted INTEGER NOT NULL,"
               " value TEXT NOT NULL);"
               "CREATE TABLE IF NOT EXISTS local_identity(singleton INTEGER PRIMARY KEY"
               " CHECK(singleton=1), replica TEXT NOT NULL)");
}

[[nodiscard]] std::int64_t parseClock(std::string_view input)
{
    std::int64_t value{};
    const auto [end, error] = std::from_chars(input.data(), input.data() + input.size(), value);
    if (error != std::errc{} || end != input.data() + input.size() || value <= 0 ||
        value > 1000000000) {
        throw std::runtime_error("Invalid logical clock");
    }
    return value;
}

void validate(const Operation& op)
{
    if (op.clock <= 0 || op.clock > 1000000000 || op.replica.empty() || op.replica.size() > 32 ||
        op.replica.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789") !=
            std::string_view::npos ||
        op.value.size() > 4096 || (op.deleted && !op.value.empty())) {
        throw std::runtime_error("Invalid operation");
    }
}

void ensureIdentity(Database& db, std::string_view replica)
{
    Statement lookup{db, "SELECT replica FROM local_identity WHERE singleton=1"};
    if (lookup.next()) {
        if (lookup.text(0) != replica) {
            throw std::runtime_error("Local replica identity changed");
        }
        return;
    }
    Statement insert{db, "INSERT INTO local_identity VALUES(1,?1)"};
    insert.bind(1, replica);
    insert.finish();
}

void bindOperation(Statement& statement, const Operation& op)
{
    statement.bind(1, op.clock);
    statement.bind(2, op.replica);
    statement.bind(3, static_cast<std::int64_t>(op.deleted));
    statement.bind(4, op.value);
}

void apply(Database& db, const Operation& op)
{
    validate(op);
    Statement existing{db, "SELECT deleted,value FROM ops WHERE clock=?1 AND replica=?2"};
    existing.bind(1, op.clock);
    existing.bind(2, op.replica);
    if (existing.next()) {
        if (existing.integer(0) != op.deleted || existing.text(1) != op.value) {
            throw std::runtime_error("Conflicting operation identity");
        }
        return;
    }
    Statement append{db, "INSERT INTO ops VALUES(?1,?2,?3,?4)"};
    bindOperation(append, op);
    append.finish();
    Statement merge{
        db,
        "INSERT INTO note VALUES(1,?1,?2,?3,?4) ON CONFLICT(singleton) DO UPDATE SET"
        " clock=excluded.clock,replica=excluded.replica,deleted=excluded.deleted,value=excluded.value"
        " WHERE (excluded.clock,excluded.replica)>(note.clock,note.replica)"};
    bindOperation(merge, op);
    merge.finish();
}

[[nodiscard]] std::int64_t nextClock(Database& db)
{
    Statement max{db, "SELECT COALESCE(MAX(clock),0) FROM ops"};
    if (!max.next() || max.integer(0) >= 1000000000) {
        throw std::runtime_error("Logical clock exhausted");
    }
    return max.integer(0) + 1;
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
        prepare(db);
        Transaction transaction{db};
        if (command == "edit" && argc == 6) {
            const std::string_view deleted{argv[4]};
            if (deleted != "0" && deleted != "1") {
                return 2;
            }
            const Operation op{nextClock(db), argv[3], deleted == "1", argv[5]};
            validate(op);
            ensureIdentity(db, op.replica);
            apply(db, op);
        } else if (command == "merge" && argc == 7) {
            const std::string_view deleted{argv[5]};
            if (deleted != "0" && deleted != "1") {
                return 2;
            }
            apply(db, {parseClock(argv[3]), argv[4], deleted == "1", argv[6]});
        } else {
            return 2;
        }
        transaction.commit();
        return 0;
    } catch (const std::exception& error) {
        std::println(stderr, "{}", error.what());
        return 1;
    }
}
