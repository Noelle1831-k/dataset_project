#include "app.h"

static const Car CARS[] = {
    {"ae86", 620, 130, 940},
    {"rx7", 700, 280, 1180},
    {"silvia", 660, 205, 1060},
    {"supra", 640, 320, 1420},
};

static const Track TRACKS[] = {
    {"coastline", 0, 5, {{42, 3}, {55, 5}, {38, 2}, {62, 6}, {48, 4}}},
    {"harbor", 120, 4, {{35, 2}, {50, 4}, {68, 7}, {44, 3}}},
    {"canyon", 60, 6, {{58, 6}, {40, 3}, {70, 8}, {36, 2}, {52, 5}, {46, 4}}},
    {"nightfall", 200, 5, {{64, 7}, {30, 2}, {54, 5}, {72, 9}, {41, 3}}},
};

static const int CAR_COUNT = (int)(sizeof(CARS) / sizeof(CARS[0]));
static const int TRACK_COUNT = (int)(sizeof(TRACKS) / sizeof(TRACKS[0]));

const Car *find_car(const char *id) {
    int index = 0;
    while (index < CAR_COUNT) {
        if (strcmp(CARS[index].id, id) == 0) {
            return &CARS[index];
        }
        index += 1;
    }
    return NULL;
}

const Track *find_track(const char *id) {
    int index = 0;
    while (index < TRACK_COUNT) {
        if (strcmp(TRACKS[index].id, id) == 0) {
            return &TRACKS[index];
        }
        index += 1;
    }
    return NULL;
}

Corner corner_at(const Track *track, int index) {
    int slot = index % track->corner_count;
    return track->corners[slot];
}

void session_init(Session *session, const Car *car, const Track *track, int fuel) {
    memset(session, 0, sizeof(Session));
    snprintf(session->car, sizeof(session->car), "%s", car->id);
    snprintf(session->track, sizeof(session->track), "%s", track->id);
    session->fuel_cap = fuel;
    session->fuel = fuel;
    session->grip_bp = 10000;
    session->power_bp = 10000;
    session->weight_bp = 10000;
    session->score = 0;
    session->combo = 0;
    session->max_combo = 0;
    session->drifts = 0;
    session->corner_index = 0;
    session->history_count = 0;
}

void snapshot_take(const Session *session, const char *kind, Snapshot *out) {
    memset(out, 0, sizeof(Snapshot));
    snprintf(out->kind, sizeof(out->kind), "%s", kind);
    out->score = session->score;
    out->combo = session->combo;
    out->max_combo = session->max_combo;
    out->fuel = session->fuel;
    out->drifts = session->drifts;
    out->corner_index = session->corner_index;
    out->grip_bp = session->grip_bp;
    out->power_bp = session->power_bp;
    out->weight_bp = session->weight_bp;
}

void history_push(Session *session, const Snapshot *record) {
    if (session->history_count >= UNDO_DEPTH) {
        int index = 1;
        while (index < UNDO_DEPTH) {
            session->history[index - 1] = session->history[index];
            index += 1;
        }
        session->history_count = UNDO_DEPTH - 1;
    }
    session->history[session->history_count] = *record;
    session->history_count += 1;
}

int garage_archive(Garage *garage, const Run *run, Run *out) {
    if (garage->run_count >= RUN_LIMIT) {
        return 0;
    }
    Run entry = *run;
    entry.run_id = garage->next_id;
    garage->next_id += 1;
    garage->runs[garage->run_count] = entry;
    garage->run_count += 1;
    *out = entry;
    return 1;
}

int garage_drop(Garage *garage, int run_id, Run *out) {
    int index = 0;
    while (index < garage->run_count) {
        if (garage->runs[index].run_id == run_id) {
            *out = garage->runs[index];
            int move = index + 1;
            while (move < garage->run_count) {
                garage->runs[move - 1] = garage->runs[move];
                move += 1;
            }
            garage->run_count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}
