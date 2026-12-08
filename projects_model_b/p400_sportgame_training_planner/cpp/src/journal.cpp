#include "common.hpp"

namespace engine {
using namespace std;

bool jrn_record(Journal &journal, const Athlete &athlete,
                const string &planId) {
    if (journal.entries.size() >= 1024u) {
        return false;
    }
    Snapshot snapshot;
    snapshot.athleteId = athlete.id;
    snapshot.planId = planId;
    snapshot.total = athlete.total;
    snapshot.fatigue = athlete.fatigue;
    snapshot.completed = athlete.completed;
    journal.entries.push_back(snapshot);
    return true;
}

vector<Snapshot> jrn_take_last(Journal &journal, const string &athleteId,
                               int steps) {
    vector<Snapshot> selected;
    for (size_t cursor = journal.entries.size(); cursor > 0; --cursor) {
        if (selected.size() >= static_cast<size_t>(steps)) {
            break;
        }
        Snapshot &snapshot = journal.entries[cursor - 1];
        if (snapshot.athleteId == athleteId && !snapshot.used) {
            snapshot.used = true;
            selected.push_back(snapshot);
        }
    }
    return selected;
}

void jrn_replay(Athlete &athlete, const vector<Snapshot> &snapshots,
                Registry &registry) {
    for (const Snapshot &snapshot : snapshots) {
        athlete.total = snapshot.total;
        athlete.fatigue = snapshot.fatigue;
        athlete.completed = snapshot.completed;
        Plan *plan = reg_find_plan(registry, snapshot.planId);
        if (plan != nullptr) {
            plan->status = "PENDING";
            plan->score = 0;
        }
    }
}
}
