#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Journal &OperationEngine::journal() {
    return journal_;
}

Outcome OperationEngine::register_book(const Pairs &pairs) {
    Book book;
    string error;
    if (!dom_build_book(pairs, book, error)) {
        return fail(error);
    }
    if (registry_.contains(book.id)) {
        return fail("DUPLICATE");
    }
    journal_.record(registry_);
    registry_.add(book);
    vector<string> lines = {"OK REGISTER " + to_string(book.id) + " " +
                            to_string(registry_.size())};
    return succeed(lines);
}

Outcome OperationEngine::update_book(const Pairs &pairs) {
    string id_text = "";
    auto found = pairs.find("id");
    if (found != pairs.end()) {
        id_text = found->second;
    }
    i64 book_id = 0;
    string error;
    if (!lex_decode_int(id_text, 1, 1000000, book_id, error)) {
        return fail(error);
    }
    const Book *book = registry_.get(book_id);
    if (book == nullptr) {
        return fail("NOT_FOUND");
    }
    Book changed;
    if (!dom_update_book(*book, pairs, changed, error)) {
        return fail(error);
    }
    journal_.record(registry_);
    registry_.replace(changed);
    vector<string> lines = {"OK UPDATE " + to_string(book_id) + " " +
                            to_string(registry_.size())};
    return succeed(lines);
}

Outcome OperationEngine::remove_book(const Pairs &pairs) {
    if (pairs.size() != 1 || pairs.find("id") == pairs.end()) {
        return fail("BAD_ARG");
    }
    i64 book_id = 0;
    string error;
    if (!lex_decode_int(pairs.at("id"), 1, 1000000, book_id, error)) {
        return fail(error);
    }
    if (!registry_.contains(book_id)) {
        return fail("NOT_FOUND");
    }
    journal_.record(registry_);
    registry_.remove(book_id);
    vector<string> lines = {"OK REMOVE " + to_string(book_id) + " " +
                            to_string(registry_.size())};
    return succeed(lines);
}

Outcome OperationEngine::rollback(const Pairs &pairs) {
    if (pairs.size() != 1 || pairs.find("steps") == pairs.end()) {
        return fail("BAD_ARG");
    }
    i64 steps = 0;
    string error;
    if (!lex_decode_int(pairs.at("steps"), 1, 2048, steps, error)) {
        return fail(error);
    }
    if (static_cast<size_t>(steps) > journal_.depth()) {
        return fail("RANGE");
    }
    journal_.rollback(registry_, steps);
    vector<string> lines = {"OK ROLLBACK " + to_string(steps) + " " +
                            to_string(journal_.depth()) + " " +
                            to_string(registry_.size())};
    return succeed(lines);
}
}  // namespace engine
