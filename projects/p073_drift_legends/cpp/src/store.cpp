#include "app.hpp"

static const std::vector<Car> kCars = {
    {"ae86", 620, 130, 940},
    {"rx7", 700, 280, 1180},
    {"silvia", 660, 205, 1060},
    {"supra", 640, 320, 1420},
};

static const std::vector<Track> kTracks = {
    {"coastline", 0, {{42, 3}, {55, 5}, {38, 2}, {62, 6}, {48, 4}}},
    {"harbor", 120, {{35, 2}, {50, 4}, {68, 7}, {44, 3}}},
    {"canyon", 60, {{58, 6}, {40, 3}, {70, 8}, {36, 2}, {52, 5}, {46, 4}}},
    {"nightfall", 200, {{64, 7}, {30, 2}, {54, 5}, {72, 9}, {41, 3}}},
};

const Car *findCar(const std::string &id) {
    for (std::size_t i = 0; i < kCars.size(); ++i) {
        if (kCars[i].id == id) {
            return &kCars[i];
        }
    }
    return NULL;
}

const Track *findTrack(const std::string &id) {
    for (std::size_t i = 0; i < kTracks.size(); ++i) {
        if (kTracks[i].id == id) {
            return &kTracks[i];
        }
    }
    return NULL;
}

Corner cornerAt(const Track &track, int index) {
    int count = static_cast<int>(track.corners.size());
    int slot = index % count;
    return track.corners[slot];
}

Session newSession(const Car &car, const Track &track, int fuel) {
    Session session;
    session.car = car.id;
    session.track = track.id;
    session.fuelCap = fuel;
    session.fuel = fuel;
    session.gripBp = 10000;
    session.powerBp = 10000;
    session.weightBp = 10000;
    session.score = 0;
    session.combo = 0;
    session.maxCombo = 0;
    session.drifts = 0;
    session.cornerIndex = 0;
    session.history.clear();
    return session;
}

SnapshotRecord snapshot(const Session &session, const std::string &kind) {
    SnapshotRecord record;
    record.kind = kind;
    record.score = session.score;
    record.combo = session.combo;
    record.maxCombo = session.maxCombo;
    record.fuel = session.fuel;
    record.drifts = session.drifts;
    record.cornerIndex = session.cornerIndex;
    record.gripBp = session.gripBp;
    record.powerBp = session.powerBp;
    record.weightBp = session.weightBp;
    return record;
}

void pushHistory(Session &session, const SnapshotRecord &record) {
    while (static_cast<int>(session.history.size()) >= UNDO_DEPTH) {
        session.history.erase(session.history.begin());
    }
    session.history.push_back(record);
}

bool archiveRun(Garage &garage, const Run &run, Run &out) {
    if (static_cast<int>(garage.runs.size()) >= RUN_LIMIT) {
        return false;
    }
    Run entry = run;
    entry.runId = garage.nextId;
    garage.nextId += 1;
    garage.runs.push_back(entry);
    out = entry;
    return true;
}

bool dropRun(Garage &garage, int runId, Run &out) {
    for (std::size_t i = 0; i < garage.runs.size(); ++i) {
        if (garage.runs[i].runId == runId) {
            out = garage.runs[i];
            garage.runs.erase(garage.runs.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}
