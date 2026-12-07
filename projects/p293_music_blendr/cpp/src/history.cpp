#include "app.hpp"

static const int UNDO_MAX = 32;

void invert(Store &store, const HistoryRecord &record) {
    if (record.kind == "add") {
        Track discarded;
        store.remove(record.track.id, discarded);
        return;
    }
    if (record.kind == "remove") {
        store.put(record.track);
        return;
    }
    Track *track = store.find(record.track.id);
    if (track == nullptr) {
        store.put(record.track);
        track = store.find(record.track.id);
    }
    if (track != nullptr) {
        if (record.field == "bpm") {
            track->bpm = record.old_value;
        } else if (record.field == "pitch") {
            track->pitch = record.old_value;
        } else if (record.field == "gain") {
            track->gain = record.old_value;
        } else {
            track->dur = record.old_value;
        }
    }
}

std::string undo(Store &store, History &history, int steps, int &done) {
    done = 0;
    if (steps < 1 || steps > UNDO_MAX) {
        return "ERR RANGE";
    }
    if (history.size() < steps) {
        return "ERR NOHIST";
    }
    while (done < steps) {
        HistoryRecord record;
        if (!history.pop(record)) {
            break;
        }
        invert(store, record);
        done += 1;
    }
    return "";
}

bool parse_steps(const std::vector<std::string> &args, int &steps) {
    if (args.empty()) {
        steps = 1;
        return true;
    }
    if (args.size() != 1) {
        return false;
    }
    return parse_int(args[0], steps);
}
