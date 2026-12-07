#include "app.hpp"

using namespace std;

size_t history_depth(const vector<Record> &stack) {
    return stack.size();
}

void push_record(vector<Record> &stack, const Record &record) {
    stack.push_back(record);
}

void apply_inverse(Store &store, const Record &record) {
    if (record.op == "ADD") {
        Entry ignored;
        drop_row(store, record.id, ignored);
    } else if (record.op == "UPDATE") {
        put_row(store, record.prev);
    } else if (record.op == "DELETE") {
        put_row(store, record.prev);
    }
}

bool undo_last(Store &store, vector<Record> &stack, Record &record) {
    if (stack.empty()) {
        return false;
    }
    record = stack.back();
    stack.pop_back();
    apply_inverse(store, record);
    return true;
}
