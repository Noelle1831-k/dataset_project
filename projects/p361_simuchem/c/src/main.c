#include "app.h"

static void emit(const char *text) {
    printf("%s\n", text);
}

static void handle_species(Store *st, History *hist, const Tokens *toks) {
    if (toks->count != 6) {
        emit("ERR BADARG");
        return;
    }
    const char *sid = toks->items[1];
    if (!valid_id(sid)) {
        emit("ERR BADARG");
        return;
    }
    long long atoms = 0;
    long long bond = 0;
    long long entropy = 0;
    long long barrier = 0;
    if (!parse_bounded(toks->items[2], 1, 999, &atoms) ||
        !parse_bounded(toks->items[3], 0, 100000, &bond) ||
        !parse_bounded(toks->items[4], 0, 10000, &entropy) ||
        !parse_bounded(toks->items[5], 0, 100000, &barrier)) {
        emit("ERR BADARG");
        return;
    }
    if (!can_add_species(st, sid)) {
        emit("ERR LIMIT");
        return;
    }
    Species previous;
    memset(&previous, 0, sizeof(previous));
    int had_previous = register_species(st, sid, (int)atoms, (int)bond,
                                        (int)entropy, (int)barrier, &previous);
    if (had_previous) {
        record_species_change(hist, sid, &previous);
    } else {
        record_species_change(hist, sid, NULL);
    }
    char line[64];
    snprintf(line, sizeof(line), "OK SPECIES %s", sid);
    emit(line);
}

static void handle_run(Store *st, History *hist, const Tokens *toks) {
    if (toks->count != 6) {
        emit("ERR BADARG");
        return;
    }
    const char *rid = toks->items[1];
    const char *cid = toks->items[2];
    if (!valid_id(rid) || !valid_id(cid)) {
        emit("ERR BADARG");
        return;
    }
    long long temp = 0;
    long long pressure = 0;
    long long factor = 0;
    if (!parse_bounded(toks->items[3], 0, 2000, &temp) ||
        !parse_bounded(toks->items[4], 1, 10000, &pressure) ||
        !parse_bounded(toks->items[5], 0, 1000, &factor)) {
        emit("ERR BADARG");
        return;
    }
    RunRecord rec;
    memset(&rec, 0, sizeof(rec));
    int status = simulate_run(st, rid, cid, (int)temp, (int)pressure, (int)factor, &rec);
    if (status == 1) {
        emit("ERR NOENT");
        return;
    }
    if (status == 2) {
        emit("ERR LIMIT");
        return;
    }
    record_run_change(hist, &rec);
    char line[64];
    snprintf(line, sizeof(line), "OK RUN %d", rec.run_id);
    emit(line);
}

static void handle_undo(Store *st, History *hist, const Tokens *toks) {
    if (toks->count != 1) {
        emit("ERR BADARG");
        return;
    }
    if (history_depth(hist) == 0) {
        emit("ERR EMPTY");
        return;
    }
    char kind[MAX_ID_LEN];
    if (!undo_last(st, hist, kind)) {
        emit("ERR EMPTY");
        return;
    }
    char line[64];
    snprintf(line, sizeof(line), "OK UNDO %s", kind);
    emit(line);
}

static void handle_show(Store *st, const Tokens *toks) {
    if (toks->count != 2) {
        emit("ERR BADARG");
        return;
    }
    long long run_id = 0;
    if (!parse_int_strict(toks->items[1], &run_id)) {
        emit("ERR BADARG");
        return;
    }
    RunRecord *rec = find_run(st, (int)run_id);
    if (rec == NULL) {
        emit("ERR NOENT");
        return;
    }
    char line[256];
    format_run(rec, line, sizeof(line));
    emit(line);
}

static void handle_list(Store *st, const Tokens *toks) {
    if (toks->count > 2) {
        emit("ERR BADARG");
        return;
    }
    static RunRecord rows[MAX_RUNS];
    int count = 0;
    char err[MAX_ID_LEN];
    err[0] = '\0';
    bool has_filter = toks->count == 2;
    const char *raw = has_filter ? toks->items[1] : "";
    if (!filter_query(st, raw, has_filter, rows, MAX_RUNS, &count, err)) {
        char line[64];
        snprintf(line, sizeof(line), "ERR %s", err);
        emit(line);
        return;
    }
    char line[256];
    snprintf(line, sizeof(line), "COUNT %d", count);
    emit(line);
    int i = 0;
    while (i < count) {
        format_run(&rows[i], line, sizeof(line));
        emit(line);
        i += 1;
    }
}

static void handle_top(Store *st, const Tokens *toks) {
    if (toks->count != 3) {
        emit("ERR BADARG");
        return;
    }
    long long k = 0;
    char key[MAX_ID_LEN];
    if (!parse_bounded(toks->items[1], 1, 1000, &k)) {
        emit("ERR BADARG");
        return;
    }
    if (!parse_key(toks->items[2], key)) {
        emit("ERR BADARG");
        return;
    }
    static RankEntry entries[MAX_RUNS];
    int n = top_k(st, (int)k, key, entries, MAX_RUNS);
    char line[128];
    snprintf(line, sizeof(line), "TOP %d", n);
    emit(line);
    int i = 0;
    while (i < n) {
        snprintf(line, sizeof(line), "RANK %d %d %lld",
                 entries[i].position, entries[i].run_id, entries[i].value);
        emit(line);
        i += 1;
    }
}

static void handle_stats(Store *st, const Tokens *toks) {
    if (toks->count != 1) {
        emit("ERR BADARG");
        return;
    }
    Stats stats;
    collect_stats(st, &stats);
    char block[1024];
    format_stats(&stats, block, sizeof(block));
    printf("%s\n", block);
}

static void handle_reset(Store *st, History *hist, const Tokens *toks) {
    if (toks->count != 1) {
        emit("ERR BADARG");
        return;
    }
    store_reset(st);
    history_clear(hist);
    emit("OK RESET");
}

static bool dispatch(Store *st, History *hist, const char *line) {
    Tokens toks;
    parse_line(line, &toks);
    if (toks.count == 0) {
        return true;
    }
    char *cmd = toks.items[0];
    int i = 0;
    while (cmd[i] != '\0') {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = (char)(cmd[i] - 32);
        }
        i += 1;
    }
    if (strcmp(cmd, "QUIT") == 0 || strcmp(cmd, "EXIT") == 0) {
        return false;
    }
    if (strcmp(cmd, "SPECIES") == 0) {
        handle_species(st, hist, &toks);
    } else if (strcmp(cmd, "RUN") == 0) {
        handle_run(st, hist, &toks);
    } else if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(st, hist, &toks);
    } else if (strcmp(cmd, "SHOW") == 0) {
        handle_show(st, &toks);
    } else if (strcmp(cmd, "LIST") == 0) {
        handle_list(st, &toks);
    } else if (strcmp(cmd, "TOP") == 0) {
        handle_top(st, &toks);
    } else if (strcmp(cmd, "STATS") == 0) {
        handle_stats(st, &toks);
    } else if (strcmp(cmd, "RESET") == 0) {
        handle_reset(st, hist, &toks);
    } else {
        emit("ERR BADARG");
    }
    return true;
}

int main(void) {
    Store store;
    History hist;
    store_init(&store);
    history_init(&hist);
    char buffer[MAX_LINE_LEN];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (is_space_line(buffer)) {
            continue;
        }
        if (!dispatch(&store, &hist, buffer)) {
            break;
        }
    }
    return 0;
}
