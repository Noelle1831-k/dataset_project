#include "app.h"

typedef struct {
    Store store;
    History history;
} Engine;

static void set_err(char *out, int cap, const char *code) {
    snprintf(out, (size_t)cap, "ERR %s", code);
}

static void do_init(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n != 1) {
        set_err(out, cap, "ARG");
        return;
    }
    ll cap_value = 0;
    if (!int_parse(tok[0], &cap_value)) {
        set_err(out, cap, "ARG");
        return;
    }
    if (cap_value < 8 || cap_value > 512) {
        set_err(out, cap, "RANGE");
        return;
    }
    store_reset(&engine->store, (int)cap_value);
    history_clear(&engine->history);
    snprintf(out, (size_t)cap, "OK INIT");
}

static void do_car(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n != 6) {
        set_err(out, cap, "ARG");
        return;
    }
    if (!ident_ok(tok[0])) {
        set_err(out, cap, "ID");
        return;
    }
    Car car;
    const char *err = NULL;
    if (!car_build(tok, n, &car, &err)) {
        set_err(out, cap, err);
        return;
    }
    history_push(&engine->history, &engine->store);
    if (!car_put(&engine->store, &car)) {
        history_undo(&engine->history, &engine->store, 1);
        set_err(out, cap, "CAP");
        return;
    }
    snprintf(out, (size_t)cap, "OK CAR %s", car.cid);
}

static void do_track(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n != 4) {
        set_err(out, cap, "ARG");
        return;
    }
    if (!ident_ok(tok[0])) {
        set_err(out, cap, "ID");
        return;
    }
    Track track;
    const char *err = NULL;
    if (!track_build(tok, n, &track, &err)) {
        set_err(out, cap, err);
        return;
    }
    history_push(&engine->history, &engine->store);
    if (!track_put(&engine->store, &track)) {
        history_undo(&engine->history, &engine->store, 1);
        set_err(out, cap, "CAP");
        return;
    }
    snprintf(out, (size_t)cap, "OK TRACK %s", track.tid);
}

static void do_race(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n < 4) {
        set_err(out, cap, "ARG");
        return;
    }
    if (!ident_ok(tok[0])) {
        set_err(out, cap, "ID");
        return;
    }
    Race race;
    const char *err = NULL;
    if (!race_build(&engine->store, tok, n, &race, &err)) {
        set_err(out, cap, err);
        return;
    }
    history_push(&engine->history, &engine->store);
    if (!race_put(&engine->store, &race)) {
        history_undo(&engine->history, &engine->store, 1);
        set_err(out, cap, "CAP");
        return;
    }
    snprintf(out, (size_t)cap, "OK RACE %s %d", race.rid, race.n);
}

static void do_tick(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n != 2) {
        set_err(out, cap, "ARG");
        return;
    }
    Race *race = race_find(&engine->store, tok[0]);
    if (race == NULL) {
        set_err(out, cap, "NOENT");
        return;
    }
    ll steps = 0;
    if (!int_parse(tok[1], &steps)) {
        set_err(out, cap, "ARG");
        return;
    }
    if (steps < 1 || steps > 50) {
        set_err(out, cap, "RANGE");
        return;
    }
    history_push(&engine->history, &engine->store);
    RaceCar *leader = advance_race(&engine->store, race, (int)steps);
    snprintf(out, (size_t)cap, "OK TICK %s %d %s %lld", race->rid, race->tick,
             leader->cid, leader->progress);
}

static void do_undo(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n != 1) {
        set_err(out, cap, "ARG");
        return;
    }
    ll want = 0;
    if (!int_parse(tok[0], &want)) {
        set_err(out, cap, "ARG");
        return;
    }
    if (want < 1 || want > 32) {
        set_err(out, cap, "RANGE");
        return;
    }
    if (history_depth(&engine->history) == 0) {
        set_err(out, cap, "STATE");
        return;
    }
    int done = history_undo(&engine->history, &engine->store, (int)want);
    snprintf(out, (size_t)cap, "OK UNDO %d", done);
}

static void do_stats(Engine *engine, char tok[MAXARGS][MAXTOK], int n, char *out, int cap) {
    if (n != 1) {
        set_err(out, cap, "ARG");
        return;
    }
    Race *race = race_find(&engine->store, tok[0]);
    if (race == NULL) {
        set_err(out, cap, "NOENT");
        return;
    }
    stats_line(race, out, cap);
}

static int dispatch(Engine *engine, const char *line, char *out, int cap) {
    char tok[MAXARGS][MAXTOK];
    int n = tokens_split(line, tok);
    if (n == 0) {
        out[0] = '\0';
        return 0;
    }
    char name[MAXTOK];
    upper_copy(name, tok[0], MAXTOK);
    char payload[MAXARGS][MAXTOK];
    int m = n - 1;
    int i = 0;
    while (i < m) {
        snprintf(payload[i], MAXTOK, "%s", tok[i + 1]);
        i += 1;
    }
    if (strcmp(name, "QUIT") == 0) {
        return 2;
    }
    if (strcmp(name, "INIT") == 0) {
        do_init(engine, payload, m, out, cap);
        return 1;
    }
    if (!engine->store.initialized) {
        set_err(out, cap, "STATE");
        return 1;
    }
    if (strcmp(name, "CAR") == 0) {
        do_car(engine, payload, m, out, cap);
    } else if (strcmp(name, "TRACK") == 0) {
        do_track(engine, payload, m, out, cap);
    } else if (strcmp(name, "RACE") == 0) {
        do_race(engine, payload, m, out, cap);
    } else if (strcmp(name, "TICK") == 0) {
        do_tick(engine, payload, m, out, cap);
    } else if (strcmp(name, "UNDO") == 0) {
        do_undo(engine, payload, m, out, cap);
    } else if (strcmp(name, "QUERY") == 0) {
        query_handle(&engine->store, payload, m, out, cap);
    } else if (strcmp(name, "STATS") == 0) {
        do_stats(engine, payload, m, out, cap);
    } else {
        set_err(out, cap, "ARG");
    }
    return 1;
}

int main(void) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) {
        return 0;
    }
    history_init(&engine->history);
    char line[4096];
    static char out[131072];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int verdict = dispatch(engine, line, out, sizeof(out));
        if (verdict == 0) {
            continue;
        }
        if (verdict == 2) {
            free(engine);
            return 0;
        }
        printf("%s\n", out);
    }
    free(engine);
    return 0;
}
