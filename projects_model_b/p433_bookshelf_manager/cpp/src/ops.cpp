#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::register_book(const map<string, string> &fields) {
    BookResult built = dom_build_book(fields);
    if (!built.ok) return built.error;
    if (registry_.contains(built.book.id)) return "ERR DUP_ID";
    journal_.record(built.book.id, false, Book{});
    registry_.put(built.book);
    ++mutations_;
    return "OK REGISTERED " + built.book.id;
}

string OperationEngine::update_book(const map<string, string> &fields) {
    map<string, string>::const_iterator id = fields.find("id");
    if (id == fields.end() || id->second.empty()) return "ERR ARG";
    const Book *current = registry_.find(id->second);
    if (current == nullptr) return "ERR NOT_FOUND";
    Book snapshot = *current;
    BookResult changed = dom_build_update(snapshot, fields);
    if (!changed.ok) return changed.error;
    journal_.record(id->second, true, snapshot);
    registry_.put(changed.book);
    ++mutations_;
    return "OK UPDATED " + id->second;
}

string OperationEngine::remove_book(const map<string, string> &fields) {
    map<string, string>::const_iterator id = fields.find("id");
    if (id == fields.end() || id->second.empty()) return "ERR ARG";
    const Book *current = registry_.find(id->second);
    if (current == nullptr) return "ERR NOT_FOUND";
    Book snapshot = *current;
    journal_.record(id->second, true, snapshot);
    registry_.erase(id->second);
    ++mutations_;
    return "OK REMOVED " + id->second;
}

Counters OperationEngine::counters() const {
    Counters result;
    result.books = registry_.count();
    result.shelves = static_cast<i64>(registry_.shelf_counts().size());
    result.mutations = mutations_;
    result.history = journal_.depth();
    return result;
}
