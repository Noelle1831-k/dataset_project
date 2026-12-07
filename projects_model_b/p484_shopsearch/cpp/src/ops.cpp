#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine() : registry(), journal() {}

string OperationEngine::register_product(const vector<string> &args) {
    Product product = build_product(args);
    if (registry.get(product.pid) != nullptr) {
        throw ProtocolError("EXISTS", "duplicate product");
    }
    journal.capture(registry.snapshot());
    registry.add(product);
    return product.pid;
}

string OperationEngine::update_product(const vector<string> &args) {
    if (args.empty()) {
        throw ProtocolError("SYNTAX", "UPDATE expects an id");
    }
    string pid = parse_word(args[0], 16);
    const Product *current = registry.get(pid);
    if (current == nullptr) {
        throw ProtocolError("NOT_FOUND", "unknown product");
    }
    vector<string> tail(args.begin() + 1, args.end());
    NumericFields fields = numeric_fields(tail);
    Product updated = *current;
    updated.price = fields.price;
    updated.stock = fields.stock;
    updated.rating = fields.rating;
    journal.capture(registry.snapshot());
    registry.put(updated);
    return pid;
}

string OperationEngine::remove_product(const vector<string> &args) {
    if (args.size() != 1) {
        throw ProtocolError("SYNTAX", "REMOVE expects one id");
    }
    string pid = parse_word(args[0], 16);
    if (registry.get(pid) == nullptr) {
        throw ProtocolError("NOT_FOUND", "unknown product");
    }
    journal.capture(registry.snapshot());
    registry.remove(pid);
    return pid;
}

pair<i64, i64> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() > 1) {
        throw ProtocolError("SYNTAX", "ROLLBACK expects zero or one value");
    }
    i64 steps = 1;
    if (args.size() == 1) {
        steps = parse_int(args[0], 1, 100);
    }
    return journal.undo(registry, steps);
}
