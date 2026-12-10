#pragma once

#include <sqlite3.h>

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace reference {

class Database final {
public:
    explicit Database(const char* path)
    {
        if (sqlite3_open_v2(path, &m_db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr) !=
            SQLITE_OK) {
            const std::string error = m_db ? sqlite3_errmsg(m_db) : "open failed";
            sqlite3_close(m_db);
            throw std::runtime_error(error);
        }
        if (sqlite3_busy_timeout(m_db, 2000) != SQLITE_OK) {
            sqlite3_close(m_db);
            throw std::runtime_error("Cannot configure busy timeout");
        }
    }

    ~Database()
    {
        sqlite3_close(m_db);
    }

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    [[nodiscard]] sqlite3* get() const noexcept
    {
        return m_db;
    }

    void execute(const char* sql)
    {
        if (sqlite3_exec(m_db, sql, nullptr, nullptr, nullptr) != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(m_db));
        }
    }

private:
    sqlite3* m_db{};
};

class Statement final {
public:
    Statement(Database& db, const char* sql) : m_db{db.get()}
    {
        if (sqlite3_prepare_v2(m_db, sql, -1, &m_statement, nullptr) != SQLITE_OK) {
            const std::string error = sqlite3_errmsg(m_db);
            sqlite3_finalize(m_statement);
            throw std::runtime_error(error);
        }
    }

    ~Statement()
    {
        sqlite3_finalize(m_statement);
    }

    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    void bind(int index, std::string_view value)
    {
        check(sqlite3_bind_text64(
            m_statement, index, value.data(), value.size(), SQLITE_TRANSIENT, SQLITE_UTF8));
    }

    void bind(int index, std::int64_t value)
    {
        check(sqlite3_bind_int64(m_statement, index, value));
    }

    [[nodiscard]] bool next()
    {
        const auto status = sqlite3_step(m_statement);
        if (status == SQLITE_ROW) {
            return true;
        }
        if (status != SQLITE_DONE) {
            throw std::runtime_error(sqlite3_errmsg(m_db));
        }
        return false;
    }

    void finish()
    {
        if (next()) {
            throw std::runtime_error("Unexpected SQL result row");
        }
    }

    [[nodiscard]] std::int64_t integer(int column) const noexcept
    {
        return sqlite3_column_int64(m_statement, column);
    }

    [[nodiscard]] std::string text(int column) const
    {
        const auto* data = sqlite3_column_text(m_statement, column);
        if (!data) {
            throw std::runtime_error("Unexpected NULL or allocation failure");
        }
        return {
            reinterpret_cast<const char*>(data),
            static_cast<std::size_t>(sqlite3_column_bytes(m_statement, column))};
    }

private:
    void check(int status)
    {
        if (status != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(m_db));
        }
    }

    sqlite3* m_db{};
    sqlite3_stmt* m_statement{};
};

class Transaction final {
public:
    explicit Transaction(Database& db) : m_db{db}
    {
        m_db.execute("BEGIN IMMEDIATE");
    }

    ~Transaction()
    {
        if (!m_committed) {
            // Rollback must not replace the original failure.
            sqlite3_exec(m_db.get(), "ROLLBACK", nullptr, nullptr, nullptr);
        }
    }

    Transaction(const Transaction&) = delete;
    Transaction& operator=(const Transaction&) = delete;

    void commit()
    {
        m_db.execute("COMMIT");
        m_committed = true;
    }

private:
    Database& m_db;
    bool m_committed{};
};

}
