#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

static string build_game(const vector<string> &tokens, Game &out) {
    string game_id = tokens[1];
    if (!is_ident(game_id)) {
        return "ERR BAD_ID";
    }
    string name = tokens[2];
    if (!is_word(name, static_cast<size_t>(MAX_NAME_LEN))) {
        return "ERR BAD_ARGS";
    }
    string theme = tokens[8];
    if (!is_word(theme, static_cast<size_t>(MAX_THEME_LEN))) {
        return "ERR BAD_ARGS";
    }
    int numbers[5];
    for (int position = 3; position < 8; position += 1) {
        int value = 0;
        if (!parse_int_strict(tokens[static_cast<size_t>(position)], value)) {
            return "ERR BAD_ARGS";
        }
        numbers[position - 3] = value;
    }
    int minp = numbers[0];
    int maxp = numbers[1];
    int dur = numbers[2];
    int cx = numbers[3];
    int rating = numbers[4];
    if (minp < MIN_PLAYERS || maxp > MAX_PLAYERS || minp > maxp) {
        return "ERR BAD_RANGE";
    }
    if (dur < MIN_DURATION || dur > MAX_DURATION) {
        return "ERR BAD_RANGE";
    }
    if (cx < MIN_COMPLEXITY || cx > MAX_COMPLEXITY) {
        return "ERR BAD_RANGE";
    }
    if (rating < 0 || rating > MAX_RATING) {
        return "ERR BAD_RANGE";
    }
    out.id = game_id;
    out.name = name;
    out.minp = minp;
    out.maxp = maxp;
    out.dur = dur;
    out.cx = cx;
    out.rating = rating;
    out.theme = theme;
    return "";
}

vector<string> cmd_add(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 9) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    Game game;
    string problem = build_game(tokens, game);
    if (!problem.empty()) {
        lines.push_back(problem);
        return lines;
    }
    if (find_game(store, game.id) != 0) {
        lines.push_back("ERR DUP_ID");
        return lines;
    }
    if (game_count(store) >= MAX_GAMES) {
        lines.push_back("ERR FULL");
        return lines;
    }
    insert_game(store, game);
    HistRecord record;
    record.kind = K_ADD;
    record.id = game.id;
    push_record(store, record);
    store.adds += 1;
    lines.push_back("OK ADD " + game.id);
    return lines;
}

vector<string> cmd_pref(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 5) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    int numbers[3];
    for (int position = 1; position < 4; position += 1) {
        int value = 0;
        if (!parse_int_strict(tokens[static_cast<size_t>(position)], value)) {
            lines.push_back("ERR BAD_VALUE");
            return lines;
        }
        numbers[position - 1] = value;
    }
    int players = numbers[0];
    int dur = numbers[1];
    int cx = numbers[2];
    string theme = tokens[4];
    if (players < MIN_PLAYERS || players > MAX_PLAYERS) {
        lines.push_back("ERR BAD_VALUE");
        return lines;
    }
    if (dur < MIN_DURATION || dur > MAX_DURATION) {
        lines.push_back("ERR BAD_VALUE");
        return lines;
    }
    if (cx < MIN_COMPLEXITY || cx > MAX_COMPLEXITY) {
        lines.push_back("ERR BAD_VALUE");
        return lines;
    }
    if (!is_word(theme, static_cast<size_t>(MAX_THEME_LEN))) {
        lines.push_back("ERR BAD_VALUE");
        return lines;
    }
    HistRecord record;
    record.kind = K_PREF;
    record.old_prefs[0] = store.pref_players;
    record.old_prefs[1] = store.pref_dur;
    record.old_prefs[2] = store.pref_cx;
    record.old_theme = store.pref_theme;
    push_record(store, record);
    store.pref_players = players;
    store.pref_dur = dur;
    store.pref_cx = cx;
    store.pref_theme = theme;
    lines.push_back("OK PREF " + to_string(players) + " " + to_string(dur) + " " +
                    to_string(cx) + " " + theme);
    return lines;
}

bool numeric_ok(int field, int value, const Game &game) {
    if (field == F_MINP) {
        return value >= MIN_PLAYERS && value <= MAX_PLAYERS && value <= game.maxp;
    }
    if (field == F_MAXP) {
        return value >= MIN_PLAYERS && value <= MAX_PLAYERS && value >= game.minp;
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
    return false;
}

vector<string> cmd_update(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 4) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    Game *game = find_game_mut(store, tokens[1]);
    if (game == 0) {
        lines.push_back("ERR NO_GAME");
        return lines;
    }
    int field = field_id(tokens[2]);
    if (field == 0) {
        lines.push_back("ERR BAD_FIELD");
        return lines;
    }
    string raw = tokens[3];
    int old_int = 0;
    string old_str = "";
    int value = 0;
    if (field == F_NAME) {
        if (!is_word(raw, static_cast<size_t>(MAX_NAME_LEN))) {
            lines.push_back("ERR BAD_VALUE");
            return lines;
        }
        old_str = game->name;
    } else if (field == F_THEME) {
        if (!is_word(raw, static_cast<size_t>(MAX_THEME_LEN))) {
            lines.push_back("ERR BAD_VALUE");
            return lines;
        }
        old_str = game->theme;
    } else {
        if (!parse_int_strict(raw, value) || !numeric_ok(field, value, *game)) {
            lines.push_back("ERR BAD_VALUE");
            return lines;
        }
        if (field == F_MINP) {
            old_int = game->minp;
        } else if (field == F_MAXP) {
            old_int = game->maxp;
        } else if (field == F_DUR) {
            old_int = game->dur;
        } else if (field == F_CX) {
            old_int = game->cx;
        } else {
            old_int = game->rating;
        }
    }
    HistRecord record;
    record.kind = K_UPDATE;
    record.id = game->id;
    record.field = field;
    record.old_int = old_int;
    record.old_str = old_str;
    push_record(store, record);
    if (field == F_NAME) {
        game->name = raw;
    } else if (field == F_THEME) {
        game->theme = raw;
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
    lines.push_back("OK UPDATE " + game->id + " " + tokens[2] + " " + raw);
    return lines;
}

vector<string> cmd_del(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    const Game *game = find_game(store, tokens[1]);
    if (game == 0) {
        lines.push_back("ERR NO_GAME");
        return lines;
    }
    Game snapshot = clone_game(*game);
    remove_game(store, tokens[1]);
    HistRecord record;
    record.kind = K_DEL;
    record.id = snapshot.id;
    record.snapshot = snapshot;
    push_record(store, record);
    lines.push_back("OK DEL " + snapshot.id);
    return lines;
}
