#include "app.h"

int record_count(const Session *session) {
    return session->history_count;
}

int undo(Session *session, Snapshot *out) {
    if (session->history_count <= 0) {
        return 0;
    }
    session->history_count -= 1;
    *out = session->history[session->history_count];
    session->score = out->score;
    session->combo = out->combo;
    session->max_combo = out->max_combo;
    session->fuel = out->fuel;
    session->drifts = out->drifts;
    session->corner_index = out->corner_index;
    session->grip_bp = out->grip_bp;
    session->power_bp = out->power_bp;
    session->weight_bp = out->weight_bp;
    return 1;
}

int replay(Session *session, Snapshot *records, int count) {
    int restored = 0;
    while (restored < count) {
        history_push(session, &records[restored]);
        restored += 1;
    }
    return restored;
}
