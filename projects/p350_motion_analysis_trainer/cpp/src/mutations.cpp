#include "app.hpp"

std::string addRecord(Store &store, History &history, int id, const std::string &athlete,
                      const std::string &sport, int score, int frames) {
    if (!validAthlete(athlete)) {
        return "ERR ARGS";
    }
    if (store.contains(id)) {
        return "ERR DUP_ID";
    }
    if (store.size() >= MAX_RECORDS) {
        return "ERR STATE";
    }
    Record rec;
    rec.id = id;
    rec.athlete = athlete;
    rec.sport = sport;
    rec.score = score;
    rec.frames = frames;
    if (!store.insert(rec)) {
        return "ERR STATE";
    }
    history.pushDelete(id);
    return "OK ADD " + std::to_string(id);
}

std::string updateRecord(Store &store, History &history, int id, int score, int frames) {
    Record *rec = store.get(id);
    if (rec == nullptr) {
        return "ERR NOT_FOUND";
    }
    history.pushUpdate(id, rec->score, rec->frames);
    rec->score = score;
    rec->frames = frames;
    return "OK UPDATE " + std::to_string(id);
}

std::string deleteRecord(Store &store, History &history, int id) {
    Record *rec = store.get(id);
    if (rec == nullptr) {
        return "ERR NOT_FOUND";
    }
    Record snapshot = *rec;
    history.pushAdd(snapshot);
    store.remove(id);
    return "OK DEL " + std::to_string(id);
}
