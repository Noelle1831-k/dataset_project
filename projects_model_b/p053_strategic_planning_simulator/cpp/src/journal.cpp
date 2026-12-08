#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Transaction& transaction) {
    entries.push_back(transaction);
}

size_t Journal::depth() const {
    return entries.size();
}

Transaction Journal::pop_last() {
    Transaction entry = entries.back();
    entries.pop_back();
    return entry;
}

void Journal::clear() {
    entries.clear();
}

vector<string> Journal::snapshot_ids(size_t count) const {
    vector<string> ids;
    size_t take = min(count, entries.size());
    for (size_t index = entries.size() - take; index < entries.size(); ++index) {
        ids.push_back(entries[index].pid);
    }
    return ids;
}
