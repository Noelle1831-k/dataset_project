#include "app.hpp"

bool addTrack(Store &store, History &history, const std::vector<std::string> &args,
              Track &out, std::string &error) {
    if (args.size() != 6) {
        error = "ERR ARGS";
        return false;
    }
    std::vector<int> fields;
    if (!parseTrackArgs(args, fields)) {
        error = "ERR RANGE";
        return false;
    }
    if (store.has(fields[0])) {
        error = "ERR EXISTS";
        return false;
    }
    out = Track(fields[0], fields[1], fields[2], fields[3], fields[4], fields[5]);
    store.add(out);
    history.record("ADD", out.id, false, Track());
    return true;
}

bool updateTrack(Store &store, History &history, const std::vector<std::string> &args,
                 Track &out, std::string &error) {
    if (args.size() != 6) {
        error = "ERR ARGS";
        return false;
    }
    std::vector<int> fields;
    if (!parseTrackArgs(args, fields)) {
        error = "ERR RANGE";
        return false;
    }
    Track *current = store.get(fields[0]);
    if (current == NULL) {
        error = "ERR NOT_FOUND";
        return false;
    }
    Track before = current->copy();
    current->bpm = fields[1];
    current->energy = fields[2];
    current->acoustic = fields[3];
    current->valence = fields[4];
    current->duration = fields[5];
    history.record("UPDATE", current->id, true, before);
    out = current->copy();
    return true;
}

bool deleteTrack(Store &store, History &history, const std::vector<std::string> &args,
                 int &trackId, std::string &error) {
    if (args.size() != 1) {
        error = "ERR ARGS";
        return false;
    }
    if (!parseId(args[0], trackId)) {
        error = "ERR RANGE";
        return false;
    }
    Track *current = store.get(trackId);
    if (current == NULL) {
        error = "ERR NOT_FOUND";
        return false;
    }
    Track before = current->copy();
    store.remove(trackId);
    history.record("DEL", trackId, true, before);
    return true;
}
