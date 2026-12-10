import example.domain;
import example.application;
import example.adapter;

int main()
{
    example::MemoryStore store;
    if (example::submit(store, example::Quantity{0}) || store.value() != 0) {
        return 1;
    }
    if (!example::submit(store, example::Quantity{4}) || store.value() != 4) {
        return 2;
    }
    return 0;
}
