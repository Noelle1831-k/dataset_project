#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 replayEntries(Journal &journal, Registry &reg, i64 steps) {
    i64 replayed = 0;
    while (replayed < steps && !journal.entries.empty()) {
        JournalEntry entry = journal.entries.back();
        journal.entries.pop_back();
        if (entry.hadPrior) {
            registryRestore(reg, entry.prior);
        } else {
            registryRemove(reg, entry.devId);
        }
        replayed += 1;
    }
    journal.replays += 1;
    return replayed;
}

}  // namespace

void journalRecord(Journal &journal, const string &devId, const Device *prior) {
    JournalEntry entry;
    entry.devId = devId;
    if (prior != nullptr) {
        entry.hadPrior = true;
        entry.prior = *prior;
    }
    journal.entries.push_back(entry);
}

vector<string> opRollback(Registry &reg, Journal &journal, i64 &seq, const Fields &fields) {
    static const vector<string> allowed = {"steps"};
    string err;
    if (!checkShape(fields, allowed, allowed, err)) {
        return vector<string>{"ERR " + err};
    }
    i64 steps = 0;
    if (!decodeInt(fields.get("steps"), steps)) {
        return vector<string>{"ERR ARG"};
    }
    if (steps < STEPS_MIN || steps > STEPS_MAX) {
        return vector<string>{"ERR RANGE"};
    }
    if (journal.entries.empty()) {
        return vector<string>{"ERR EMPTY"};
    }
    if (steps > static_cast<i64>(journal.entries.size())) {
        return vector<string>{"ERR RANGE"};
    }
    i64 replayed = replayEntries(journal, reg, steps);
    seq += 1;
    return vector<string>{"ROLLBACK steps=" + to_string(replayed) + " seq=" + to_string(seq)};
}

}  // namespace engine
