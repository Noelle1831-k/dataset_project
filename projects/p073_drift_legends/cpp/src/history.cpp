#include "app.hpp"

int recordCount(const Session &session) {
    return static_cast<int>(session.history.size());
}

bool undo(Session &session, SnapshotRecord &out) {
    if (session.history.empty()) {
        return false;
    }
    out = session.history.back();
    session.history.pop_back();
    session.score = out.score;
    session.combo = out.combo;
    session.maxCombo = out.maxCombo;
    session.fuel = out.fuel;
    session.drifts = out.drifts;
    session.cornerIndex = out.cornerIndex;
    session.gripBp = out.gripBp;
    session.powerBp = out.powerBp;
    session.weightBp = out.weightBp;
    return true;
}

int replay(Session &session, std::vector<SnapshotRecord> &records) {
    int restored = 0;
    while (!records.empty()) {
        SnapshotRecord record = records.front();
        records.erase(records.begin());
        pushHistory(session, record);
        restored += 1;
    }
    return restored;
}
