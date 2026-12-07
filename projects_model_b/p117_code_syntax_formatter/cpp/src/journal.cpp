#include "common.hpp"

using namespace std;
using namespace engine;

int JournalLog::record(const Document& document) {
    auto& bucket = history_[document.ident];
    bucket.push_back(clone_document(document));
    if (static_cast<int>(bucket.size()) > kMaxHistory) bucket.pop_front();
    return static_cast<int>(bucket.size());
}

Document JournalLog::rewind(const string& ident, int steps) {
    auto found = history_.find(ident);
    if (found == history_.end() || steps < 1 || static_cast<int>(found->second.size()) < steps) {
        throw EngineError("RANGE");
    }
    Document target;
    for (int count = 0; count < steps; ++count) {
        target = found->second.back();
        found->second.pop_back();
    }
    return target;
}

int JournalLog::depth(const string& ident) const {
    auto found = history_.find(ident);
    return found == history_.end() ? 0 : static_cast<int>(found->second.size());
}

void JournalLog::forget(const string& ident) {
    history_.erase(ident);
}
