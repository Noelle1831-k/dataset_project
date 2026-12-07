#include "app.h"

typedef struct {
    Store store;
    History history;
} Engine;

static int field_read(const Track *track, const char *field) {
    if (strcmp(field, "bpm") == 0) {
        return track->bpm;
    }
    if (strcmp(field, "pitch") == 0) {
        return track->pitch;
    }
    if (strcmp(field, "gain") == 0) {
        return track->gain;
    }
    return track->dur;
}

static void field_update(Track *track, const char *field, int value) {
    if (strcmp(field, "bpm") == 0) {
        track->bpm = value;
    } else if (strcmp(field, "pitch") == 0) {
        track->pitch = value;
    } else if (strcmp(field, "gain") == 0) {
        track->gain = value;
    } else {
        track->dur = value;
    }
}

static void engine_init(Engine *engine) {
    store_init(&engine->store, STORE_CAP);
    history_init(&engine->history);
}

static void do_load(Engine *engine, char **args, int nargs) {
    Track track;
    char err[32];
    if (!load_track(&engine->store, args, nargs, &track, err)) {
        printf("%s\n", err);
        return;
    }
    history_record_add(&engine->history, &track);
    printf("OK LOAD %s %d\n", track.id, score_of(&track));
}

static void do_set(Engine *engine, char **args, int nargs) {
    char id[ID_MAX];
    char field[FIELD_MAX];
    int value = 0;
    char err[32];
    if (!set_track(&engine->store, args, nargs, id, field, &value, err)) {
        printf("%s\n", err);
        return;
    }
    Track track;
    if (!store_get(&engine->store, id, &track)) {
        printf("ERR UNKNOWN\n");
        return;
    }
    int old_value = field_read(&track, field);
    history_record_set(&engine->history, &track, field, old_value);
    field_update(&track, field, value);
    store_put(&engine->store, &track);
    printf("OK SET %s %s %d\n", id, field, value);
}

static void do_del(Engine *engine, char **args, int nargs) {
    Track track;
    char err[32];
    if (!delete_track(&engine->store, args, nargs, &track, err)) {
        printf("%s\n", err);
        return;
    }
    Track removed;
    if (store_remove(&engine->store, track.id, &removed)) {
        history_record_remove(&engine->history, &removed);
    }
    printf("OK DEL %s\n", track.id);
}

static void do_blend(Engine *engine, char **args, int nargs) {
    Track track;
    char err[32];
    if (!blend_tracks(&engine->store, args, nargs, &track, err)) {
        printf("%s\n", err);
        return;
    }
    if (!store_put(&engine->store, &track)) {
        printf("ERR LIMIT\n");
        return;
    }
    history_record_add(&engine->history, &track);
    printf("OK BLEND %s %d %d %d\n", track.id, track.bpm, track.gain, track.dur);
}

static void do_list(Engine *engine, char **args, int nargs) {
    int lo = 0;
    int hi = 0;
    char err[32];
    if (!parse_range(args, nargs, &lo, &hi, err)) {
        printf("%s\n", err);
        return;
    }
    Track tracks[STORE_CAP];
    int count = scan_range(&engine->store, lo, hi, tracks, STORE_CAP);
    render_list(tracks, count);
}

static void do_rank(Engine *engine, char **args, int nargs) {
    int k = 0;
    if (!parse_k(args, nargs, &k)) {
        printf("ERR ARG\n");
        return;
    }
    RankEntry entries[STORE_CAP];
    int count = rank_entries(&engine->store, entries, STORE_CAP);
    if (count > k) {
        count = k;
    }
    render_rank(entries, count);
}

static void do_stats(Engine *engine, char **args, int nargs) {
    (void)args;
    if (nargs != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    char buffer[256];
    stats_line(&engine->store, buffer, 256);
    printf("%s\n", buffer);
}

static void do_undo(Engine *engine, char **args, int nargs) {
    int steps = 0;
    if (!parse_steps(args, nargs, &steps)) {
        printf("ERR ARG\n");
        return;
    }
    int done = 0;
    char err[32];
    if (!undo(&engine->store, &engine->history, steps, &done, err)) {
        printf("%s\n", err);
        return;
    }
    printf("OK UNDO %d\n", done);
}

static void dispatch(Engine *engine, const char *command, char **args, int nargs) {
    if (strcmp(command, "LOAD") == 0) {
        do_load(engine, args, nargs);
        return;
    }
    if (strcmp(command, "SET") == 0) {
        do_set(engine, args, nargs);
        return;
    }
    if (strcmp(command, "DEL") == 0) {
        do_del(engine, args, nargs);
        return;
    }
    if (strcmp(command, "BLEND") == 0) {
        do_blend(engine, args, nargs);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        do_list(engine, args, nargs);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        do_rank(engine, args, nargs);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        do_stats(engine, args, nargs);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        do_undo(engine, args, nargs);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Engine engine;
    engine_init(&engine);
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[TOKEN_MAX][TOKEN_LEN];
        int ntok = split_tokens(line, tokens, TOKEN_MAX);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char *args[TOKEN_MAX];
        int i = 1;
        while (i < ntok) {
            args[i - 1] = tokens[i];
            i += 1;
        }
        dispatch(&engine, tokens[0], args, ntok - 1);
    }
    return 0;
}
