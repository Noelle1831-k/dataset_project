#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const i64 kMaxRollback = 1000;

}  // namespace

void engine::jrnInit(Journal &journal) {
    journal.entries.clear();
}

void engine::jrnRecord(Journal &journal, const string &label, const Snapshot &state,
                       std::size_t keep) {
    journal.entries.push_back(JournalEntry{label, state});
    while (journal.entries.size() > keep) {
        journal.entries.pop_front();
    }
}

i64 engine::jrnDepth(const Journal &journal) {
    return static_cast<i64>(journal.entries.size());
}

bool engine::jrnUndo(Journal &journal, i64 n, Snapshot &state, string &err, i64 &actual) {
    i64 depth = jrnDepth(journal);
    if (depth == 0) {
        err = "EMPTY";
        return false;
    }
    if (n < 1 || n > kMaxRollback) {
        err = "BAD_VALUE";
        return false;
    }
    if (n > depth) {
        err = "BAD_ARG";
        return false;
    }
    size_t index = journal.entries.size() - static_cast<size_t>(n);
    state = journal.entries[index].state;
    journal.entries.erase(journal.entries.begin() + static_cast<ptrdiff_t>(index),
                          journal.entries.end());
    actual = n;
    return true;
}
