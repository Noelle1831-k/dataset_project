#include "common.h"

static const int PLAYER_MIN = 1;
static const int PLAYER_MAX = 12;
static const int MINUTE_MIN = 5;
static const int MINUTE_MAX = 600;
static const int COMPLEXITY_MIN = 1;
static const int COMPLEXITY_MAX = 5;
static const int RATING_MIN = 0;
static const int RATING_MAX = 100;
static const int TOP_MIN = 1;
static const int TOP_MAX = 50;

static const char *const GAME_KEYS[] = {
    "id", "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"};

static bool dom_range(int64_t value, int low, int high, const char *field, Error *err) {
    if (value < low || value > high) {
        err_set(err, "BAD_ARG", field);
        return false;
    }
    return true;
}

bool dom_token(const char *raw, size_t limit, bool lower, char *out, size_t cap) {
    size_t length = strlen(raw);
    if (length == 0 || length > limit || length + 1 > cap) return false;
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        if (lower && ch >= 'A' && ch <= 'Z') ch = (char)(ch - 'A' + 'a');
        out[index] = ch;
    }
    out[length] = '\0';
    return true;
}

static int dom_theme_compare(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

bool dom_parse_themes(const char *raw, char themes[MAX_THEMES][THEME_LEN], int *count, Error *err) {
    int used = 0;
    const char *start = raw;
    while (true) {
        const char *comma = strchr(start, ',');
        size_t length = comma == NULL ? strlen(start) : (size_t)(comma - start);
        if (length == 0 || length > 16 || used >= MAX_THEMES) {
            err_set(err, "BAD_ARG", "themes");
            return false;
        }
        char temp[THEME_LEN];
        memcpy(temp, start, length);
        temp[length] = '\0';
        if (!dom_token(temp, 16, true, themes[used], THEME_LEN)) {
            err_set(err, "BAD_ARG", "themes");
            return false;
        }
        for (int index = 0; index < used; ++index) {
            if (strcmp(themes[index], themes[used]) == 0) {
                err_set(err, "BAD_ARG", "themes");
                return false;
            }
        }
        ++used;
        if (comma == NULL) break;
        start = comma + 1;
    }
    if (used == 0) {
        err_set(err, "BAD_ARG", "themes");
        return false;
    }
    qsort(themes, (size_t)used, THEME_LEN, dom_theme_compare);
    *count = used;
    return true;
}

bool dom_validate_game(const Game *game, Error *err) {
    if (!dom_token(game->id, 24, false, (char[ID_LEN]){0}, ID_LEN)) {
        err_set(err, "BAD_ARG", "id");
        return false;
    }
    if (!dom_token(game->name, 40, false, (char[NAME_LEN]){0}, NAME_LEN)) {
        err_set(err, "BAD_ARG", "name");
        return false;
    }
    if (game->min_players < PLAYER_MIN || game->min_players > PLAYER_MAX) {
        err_set(err, "BAD_ARG", "min_players");
        return false;
    }
    if (game->max_players < PLAYER_MIN || game->max_players > PLAYER_MAX) {
        err_set(err, "BAD_ARG", "max_players");
        return false;
    }
    if (game->min_players > game->max_players) {
        err_set(err, "BAD_ARG", "players");
        return false;
    }
    if (game->minutes < MINUTE_MIN || game->minutes > MINUTE_MAX) {
        err_set(err, "BAD_ARG", "minutes");
        return false;
    }
    if (game->complexity < COMPLEXITY_MIN || game->complexity > COMPLEXITY_MAX) {
        err_set(err, "BAD_ARG", "complexity");
        return false;
    }
    if (game->rating < RATING_MIN || game->rating > RATING_MAX) {
        err_set(err, "BAD_ARG", "rating");
        return false;
    }
    if (game->theme_count < 1 || game->theme_count > MAX_THEMES) {
        err_set(err, "BAD_ARG", "themes");
        return false;
    }
    return true;
}

bool dom_build_game(const LexLine *line, Game *out, Error *err) {
    if (!lex_ensure_allowed(line, GAME_KEYS, sizeof(GAME_KEYS) / sizeof(GAME_KEYS[0]), err))
        return false;
    if (!lex_ensure_required(line, GAME_KEYS, sizeof(GAME_KEYS) / sizeof(GAME_KEYS[0]), err))
        return false;
    int64_t min_players = 0, max_players = 0, minutes = 0, complexity = 0, rating = 0;
    if (!lex_decode_int(line, "min_players", true, 0, &min_players, err)) return false;
    if (!lex_decode_int(line, "max_players", true, 0, &max_players, err)) return false;
    if (!lex_decode_int(line, "minutes", true, 0, &minutes, err)) return false;
    if (!lex_decode_int(line, "complexity", true, 0, &complexity, err)) return false;
    if (!lex_decode_int(line, "rating", true, 0, &rating, err)) return false;
    Game game;
    memset(&game, 0, sizeof(game));
    if (!dom_parse_themes(lex_arg(line, "themes"), game.themes, &game.theme_count, err))
        return false;
    if (!dom_token(lex_arg(line, "id"), 24, false, game.id, ID_LEN)) {
        err_set(err, "BAD_ARG", "id");
        return false;
    }
    if (!dom_token(lex_arg(line, "name"), 40, false, game.name, NAME_LEN)) {
        err_set(err, "BAD_ARG", "name");
        return false;
    }
    if (!dom_range(min_players, PLAYER_MIN, PLAYER_MAX, "min_players", err)) return false;
    if (!dom_range(max_players, PLAYER_MIN, PLAYER_MAX, "max_players", err)) return false;
    if (!dom_range(minutes, MINUTE_MIN, MINUTE_MAX, "minutes", err)) return false;
    if (!dom_range(complexity, COMPLEXITY_MIN, COMPLEXITY_MAX, "complexity", err)) return false;
    if (!dom_range(rating, RATING_MIN, RATING_MAX, "rating", err)) return false;
    game.min_players = (int)min_players;
    game.max_players = (int)max_players;
    game.minutes = (int)minutes;
    game.complexity = (int)complexity;
    game.rating = (int)rating;
    if (!dom_validate_game(&game, err)) return false;
    *out = game;
    return true;
}

bool dom_apply_patch(const Game *game, const LexLine *line, Game *out, Error *err) {
    Game fresh = *game;
    int changed = 0;
    bool bad_name = false;
    int64_t min_players = game->min_players;
    int64_t max_players = game->max_players;
    int64_t minutes = game->minutes;
    int64_t complexity = game->complexity;
    int64_t rating = game->rating;
    if (lex_has(line, "name")) {
        ++changed;
        bad_name = !dom_token(lex_arg(line, "name"), 40, false, fresh.name, NAME_LEN);
        if (bad_name) fresh.name[0] = '\0';
    }
    if (lex_has(line, "min_players")) { ++changed; if (!lex_decode_int(line, "min_players", true, 0, &min_players, err)) return false; }
    if (lex_has(line, "max_players")) { ++changed; if (!lex_decode_int(line, "max_players", true, 0, &max_players, err)) return false; }
    if (lex_has(line, "minutes")) { ++changed; if (!lex_decode_int(line, "minutes", true, 0, &minutes, err)) return false; }
    if (lex_has(line, "complexity")) { ++changed; if (!lex_decode_int(line, "complexity", true, 0, &complexity, err)) return false; }
    if (lex_has(line, "rating")) { ++changed; if (!lex_decode_int(line, "rating", true, 0, &rating, err)) return false; }
    if (lex_has(line, "themes")) {
        ++changed;
        if (!dom_parse_themes(lex_arg(line, "themes"), fresh.themes, &fresh.theme_count, err))
            return false;
    }
    if (changed == 0) {
        err_set(err, "MISSING", "field");
        return false;
    }
    if (bad_name) {
        err_set(err, "BAD_ARG", "name");
        return false;
    }
    if (!dom_range(min_players, PLAYER_MIN, PLAYER_MAX, "min_players", err)) return false;
    if (!dom_range(max_players, PLAYER_MIN, PLAYER_MAX, "max_players", err)) return false;
    if (!dom_range(minutes, MINUTE_MIN, MINUTE_MAX, "minutes", err)) return false;
    if (!dom_range(complexity, COMPLEXITY_MIN, COMPLEXITY_MAX, "complexity", err)) return false;
    if (!dom_range(rating, RATING_MIN, RATING_MAX, "rating", err)) return false;
    fresh.min_players = (int)min_players;
    fresh.max_players = (int)max_players;
    fresh.minutes = (int)minutes;
    fresh.complexity = (int)complexity;
    fresh.rating = (int)rating;
    if (!dom_validate_game(&fresh, err)) return false;
    *out = fresh;
    return true;
}

bool dom_build_preferences(const LexLine *line, Preferences *out, Error *err) {
    static const char *const allowed[] = {"players", "minutes", "complexity", "themes", "top"};
    static const char *const required[] = {"players", "minutes", "complexity"};
    if (!lex_ensure_allowed(line, allowed, 5, err)) return false;
    if (!lex_ensure_required(line, required, 3, err)) return false;
    int64_t players = 0, minutes = 0, complexity = 0, top = 5;
    if (!lex_decode_int(line, "players", true, 0, &players, err)) return false;
    if (!lex_decode_int(line, "minutes", true, 0, &minutes, err)) return false;
    if (!lex_decode_int(line, "complexity", true, 0, &complexity, err)) return false;
    Preferences pref;
    memset(&pref, 0, sizeof(pref));
    if (lex_has(line, "themes") &&
        !dom_parse_themes(lex_arg(line, "themes"), pref.themes, &pref.theme_count, err))
        return false;
    if (!lex_decode_int(line, "top", false, 5, &top, err)) return false;
    if (!dom_range(players, PLAYER_MIN, PLAYER_MAX, "players", err)) return false;
    if (!dom_range(minutes, MINUTE_MIN, MINUTE_MAX, "minutes", err)) return false;
    if (!dom_range(complexity, COMPLEXITY_MIN, COMPLEXITY_MAX, "complexity", err)) return false;
    if (!dom_range(top, TOP_MIN, TOP_MAX, "top", err)) return false;
    pref.players = (int)players;
    pref.minutes = (int)minutes;
    pref.complexity = (int)complexity;
    pref.top = (int)top;
    *out = pref;
    return true;
}
