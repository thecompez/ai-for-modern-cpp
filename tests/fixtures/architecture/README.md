# Architecture reference slice

A deliberately small, build-verified module example: domain owns the value
and validation, application owns the use case and compile-time store port,
adapter supplies memory persistence, and the test executable composes them.
The application does not import the adapter. Invalid input must not mutate
storage. This is a lightweight ports-and-adapters example, not a production
database, desktop, distributed service, or a complete DDD implementation.

Run the root CMake build and CTest architecture_reference_tests.
The manifest scopes the lexical fitness check to these module sources:
cmake -S tools/source_audit -B build/source-audit -G Ninja
cmake --build build/source-audit
cmake -DAUDIT=build/source-audit/aimcpp_source_audit -DMANIFEST=tests/fixtures/architecture/architecture.json -P scripts/check-architecture.cmake
