#include "sqlite_store.hpp"

#include <print>
#include <string_view>

int main(int argc, char** argv)
{
    if (argc != 4) {
        return 2;
    }

    try {
        reference::Database database{argv[1]};
        reference::Statement query{database, argv[2]};
        return query.next() && query.text(0) == std::string_view{argv[3]} && !query.next() ? 0 : 1;
    } catch (const std::exception& error) {
        std::println(stderr, "{}", error.what());
        return 1;
    }
}
