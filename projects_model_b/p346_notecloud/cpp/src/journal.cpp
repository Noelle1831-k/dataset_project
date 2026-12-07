#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::depth() const {
    return entries.size();
}

void Journal::record(const JournalEntry& entry) {
    entries.push_back(entry);
    applied += 1;
}

i64 Journal::undo(Registry& reg, i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(entries.size())) {
        throw ProtocolError("RANGE");
    }
    i64 done = 0;
    while (done < steps) {
        JournalEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == "add_nb") {
            reg.drop_notebook(entry.nb);
        } else if (entry.kind == "add_note") {
            reg.delete_note(entry.note);
        } else if (entry.kind == "upd_note") {
            reg.restore_note(entry.before);
        } else if (entry.kind == "rm_note") {
            reg.restore_note(entry.before);
        }
        done += 1;
    }
    return done;
}
