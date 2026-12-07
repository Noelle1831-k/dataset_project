#include "app.h"

static void record_zero(HistRecord *record) {
    memset(record, 0, sizeof(HistRecord));
}

int build_game(char **toks, Game *out, const char **problem) {
    int numbers[5];
    int position = 0;
    int minp = 0;
    int maxp = 0;
    int dur = 0;
    int cx = 0;
    int rating = 0;
    if (!is_ident(toks[1])) {
        *problem = "ERR BAD_ID";
        return 0;
    }
    if (!is_word(toks[2], MAX_NAME_LEN)) {
        *problem = "ERR BAD_ARGS";
        return 0;
    }
    if (!is_word(toks[8], MAX_THEME_LEN)) {
        *problem = "ERR BAD_ARGS";
        return 0;
    }
    while (position < 5) {
        int value = 0;
        if (!parse_int_strict(toks[position + 3], &value)) {
            *problem = "ERR BAD_ARGS";
            return 0;
        }
        numbers[position] = value;
        position += 1;
    }
    minp = numbers[0];
    maxp = numbers[1];
    dur = numbers[2];
    cx = numbers[3];
    rating = numbers[4];
    if (minp < MIN_PLAYERS || maxp > MAX_PLAYERS || minp > maxp) {
        *problem = "ERR BAD_RANGE";
        return 0;
    }
    if (dur < MIN_DURATION || dur > MAX_DURATION) {
        *problem = "ERR BAD_RANGE";
        return 0;
    }
    if (cx < MIN_COMPLEXITY || cx > MAX_COMPLEXITY) {
        *problem = "ERR BAD_RANGE";
        return 0;
    }
    if (rating < 0 || rating > MAX_RATING) {
        *problem = "ERR BAD_RANGE";
        return 0;
    }
    snprintf(out->id, ID_BUF, "%s", toks[1]);
    snprintf(out->name, NAME_BUF, "%s", toks[2]);
    snprintf(out->theme, THEME_BUF, "%s", toks[8]);
    out->minp = minp;
    out->maxp = maxp;
    out->dur = dur;
    out->cx = cx;
    out->rating = rating;
    *problem = NULL;
    return 1;
}

void cmd_add(Store *store, char **toks, int ntok, Out *out) {
    Game game;
    const char *problem = NULL;
    HistRecord record;
    char line[OUT_LINE_LEN];
    if (ntok != 9) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    if (!build_game(toks, &game, &problem)) {
        out_add(out, problem);
        return;
    }
    if (find_game(store, game.id) != NULL) {
        out_add(out, "ERR DUP_ID");
        return;
    }
    if (game_count(store) >= MAX_GAMES) {
        out_add(out, "ERR FULL");
        return;
    }
    insert_game(store, &game);
    record_zero(&record);
    record.kind = K_ADD;
    snprintf(record.id, ID_BUF, "%s", game.id);
    push_record(store, &record);
    store->adds += 1;
    snprintf(line, sizeof line, "OK ADD %s", game.id);
    out_add(out, line);
}

void cmd_pref(Store *store, char **toks, int ntok, Out *out) {
    int numbers[3];
    int position = 0;
    int players = 0;
    int dur = 0;
    int cx = 0;
    HistRecord record;
    char line[OUT_LINE_LEN];
    if (ntok != 5) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    while (position < 3) {
        int value = 0;
        if (!parse_int_strict(toks[position + 1], &value)) {
            out_add(out, "ERR BAD_VALUE");
            return;
        }
        numbers[position] = value;
        position += 1;
    }
    players = numbers[0];
    dur = numbers[1];
    cx = numbers[2];
    if (players < MIN_PLAYERS || players > MAX_PLAYERS) {
        out_add(out, "ERR BAD_VALUE");
        return;
    }
    if (dur < MIN_DURATION || dur > MAX_DURATION) {
        out_add(out, "ERR BAD_VALUE");
        return;
    }
    if (cx < MIN_COMPLEXITY || cx > MAX_COMPLEXITY) {
        out_add(out, "ERR BAD_VALUE");
        return;
    }
    if (!is_word(toks[4], MAX_THEME_LEN)) {
        out_add(out, "ERR BAD_VALUE");
        return;
    }
    record_zero(&record);
    record.kind = K_PREF;
    record.old_prefs[0] = store->pref_players;
    record.old_prefs[1] = store->pref_dur;
    record.old_prefs[2] = store->pref_cx;
    snprintf(record.old_theme, THEME_BUF, "%s", store->pref_theme);
    push_record(store, &record);
    store->pref_players = players;
    store->pref_dur = dur;
    store->pref_cx = cx;
    snprintf(store->pref_theme, THEME_BUF, "%s", toks[4]);
    snprintf(line, sizeof line, "OK PREF %d %d %d %s", players, dur, cx, toks[4]);
    out_add(out, line);
}

int numeric_ok(int field, int value, const Game *game) {
    if (field == F_MINP) {
        return value >= MIN_PLAYERS && value <= MAX_PLAYERS && value <= game->maxp;
    }
    if (field == F_MAXP) {
        return value >= MIN_PLAYERS && value <= MAX_PLAYERS && value >= game->minp;
    }
    if (field == F_DUR) {
        return value >= MIN_DURATION && value <= MAX_DURATION;
    }
    if (field == F_CX) {
        return value >= MIN_COMPLEXITY && value <= MAX_COMPLEXITY;
    }
    if (field == F_RATING) {
        return value >= 0 && value <= MAX_RATING;
    }
    return 0;
}

static int read_field(const Game *game, int field) {
    if (field == F_MINP) {
        return game->minp;
    }
    if (field == F_MAXP) {
        return game->maxp;
    }
    if (field == F_DUR) {
        return game->dur;
    }
    if (field == F_CX) {
        return game->cx;
    }
    return game->rating;
}

void cmd_update(Store *store, char **toks, int ntok, Out *out) {
    Game *game = NULL;
    int field = 0;
    int old_int = 0;
    int value = 0;
    const char *raw = NULL;
    HistRecord record;
    char line[OUT_LINE_LEN];
    if (ntok != 4) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    game = find_game(store, toks[1]);
    if (game == NULL) {
        out_add(out, "ERR NO_GAME");
        return;
    }
    field = field_id(toks[2]);
    if (field == 0) {
        out_add(out, "ERR BAD_FIELD");
        return;
    }
    raw = toks[3];
    record_zero(&record);
    record.kind = K_UPDATE;
    snprintf(record.id, ID_BUF, "%s", game->id);
    record.field = field;
    if (field == F_NAME) {
        if (!is_word(raw, MAX_NAME_LEN)) {
            out_add(out, "ERR BAD_VALUE");
            return;
        }
        snprintf(record.old_str, NAME_BUF, "%s", game->name);
    } else if (field == F_THEME) {
        if (!is_word(raw, MAX_THEME_LEN)) {
            out_add(out, "ERR BAD_VALUE");
            return;
        }
        snprintf(record.old_str, NAME_BUF, "%s", game->theme);
    } else {
        if (!parse_int_strict(raw, &value) || !numeric_ok(field, value, game)) {
            out_add(out, "ERR BAD_VALUE");
            return;
        }
        old_int = read_field(game, field);
        record.old_int = old_int;
    }
    push_record(store, &record);
    if (field == F_NAME) {
        snprintf(game->name, NAME_BUF, "%s", raw);
    } else if (field == F_THEME) {
        snprintf(game->theme, THEME_BUF, "%s", raw);
    } else if (field == F_MINP) {
        game->minp = value;
    } else if (field == F_MAXP) {
        game->maxp = value;
    } else if (field == F_DUR) {
        game->dur = value;
    } else if (field == F_CX) {
        game->cx = value;
    } else {
        game->rating = value;
    }
    snprintf(line, sizeof line, "OK UPDATE %s %s %s", game->id, toks[2], raw);
    out_add(out, line);
}

void cmd_del(Store *store, char **toks, int ntok, Out *out) {
    const Game *game = NULL;
    Game snapshot;
    HistRecord record;
    char line[OUT_LINE_LEN];
    if (ntok != 2) {
        out_add(out, "ERR BAD_ARGS");
        return;
    }
    game = find_game_const(store, toks[1]);
    if (game == NULL) {
        out_add(out, "ERR NO_GAME");
        return;
    }
    game_copy(&snapshot, game);
    remove_game(store, toks[1]);
    record_zero(&record);
    record.kind = K_DEL;
    snprintf(record.id, ID_BUF, "%s", snapshot.id);
    game_copy(&record.snapshot, &snapshot);
    push_record(store, &record);
    snprintf(line, sizeof line, "OK DEL %s", snapshot.id);
    out_add(out, line);
}
