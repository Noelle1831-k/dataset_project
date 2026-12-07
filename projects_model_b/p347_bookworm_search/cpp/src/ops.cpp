#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

std::string OperationEngine::registerBook(const Book &book) {
    if (registry_.size() >= 1024) {
        throw EngineError(Status::Range);
    }
    registry_.add(book);
    journal_.record("REGISTER", book.bid, nullptr);
    mutations_ += 1;
    return "OK " + book.bid;
}

std::string OperationEngine::update(const std::string &bid,
                                    const std::vector<std::pair<std::string, std::string>> &patch) {
    Book before = registry_.requireBook(bid);
    Book after = patchBook(before, patch);
    registry_.replace(after);
    journal_.record("UPDATE", bid, &before);
    mutations_ += 1;
    return "OK " + bid;
}

std::string OperationEngine::remove(const std::string &bid) {
    Book before = registry_.remove(bid);
    journal_.record("REMOVE", bid, &before);
    mutations_ += 1;
    return "OK " + bid;
}

std::pair<i64, std::vector<std::string>> OperationEngine::rollback(i64 steps) {
    std::pair<i64, std::vector<std::string>> outcome = journal_.replay(registry_, steps);
    mutations_ += outcome.first;
    return outcome;
}

std::pair<i64, i64> OperationEngine::usage() const {
    i64 count = registry_.size();
    i64 percent = (count * 100) / 1024;
    return std::make_pair(count, percent);
}

}  // namespace engine
