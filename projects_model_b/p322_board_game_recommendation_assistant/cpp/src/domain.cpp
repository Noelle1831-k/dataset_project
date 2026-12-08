#include "common.hpp"

using namespace std;

namespace engine {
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

static bool valid_token(const string& raw, size_t limit) {
    if (raw.empty() || raw.size() > limit) return false;
    for (char ch : raw) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) return false;
    }
    return true;
}

static string normalized_token(const string& raw, size_t limit, bool lower) {
    if (!valid_token(raw, limit)) return "";
    string result = raw;
    if (lower) {
        for (char& ch : result) {
            if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return result;
}

static void range_check(i64 value, int low, int high, const string& field) {
    if (value < low || value > high) throw ProtocolError{"BAD_ARG", field};
}

vector<string> parse_themes(const string& raw) {
    vector<string> pieces;
    size_t start = 0;
    while (true) {
        size_t comma = raw.find(',', start);
        pieces.push_back(raw.substr(start, comma == string::npos ? string::npos : comma - start));
        if (comma == string::npos) break;
        start = comma + 1;
    }
    if (pieces.empty() || pieces.size() > 4) throw ProtocolError{"BAD_ARG", "themes"};
    vector<string> clean;
    for (const string& piece : pieces) {
        string value = normalized_token(piece, 16, true);
        if (value.empty() || find(clean.begin(), clean.end(), value) != clean.end())
            throw ProtocolError{"BAD_ARG", "themes"};
        clean.push_back(value);
    }
    sort(clean.begin(), clean.end());
    return clean;
}

Game validate_game(const Game& game) {
    if (!valid_token(game.id, 24)) throw ProtocolError{"BAD_ARG", "id"};
    if (!valid_token(game.name, 40)) throw ProtocolError{"BAD_ARG", "name"};
    if (game.min_players < PLAYER_MIN || game.min_players > PLAYER_MAX)
        throw ProtocolError{"BAD_ARG", "min_players"};
    if (game.max_players < PLAYER_MIN || game.max_players > PLAYER_MAX)
        throw ProtocolError{"BAD_ARG", "max_players"};
    if (game.min_players > game.max_players) throw ProtocolError{"BAD_ARG", "players"};
    if (game.minutes < MINUTE_MIN || game.minutes > MINUTE_MAX)
        throw ProtocolError{"BAD_ARG", "minutes"};
    if (game.complexity < COMPLEXITY_MIN || game.complexity > COMPLEXITY_MAX)
        throw ProtocolError{"BAD_ARG", "complexity"};
    if (game.rating < RATING_MIN || game.rating > RATING_MAX)
        throw ProtocolError{"BAD_ARG", "rating"};
    if (game.themes.empty() || game.themes.size() > 4)
        throw ProtocolError{"BAD_ARG", "themes"};
    return game;
}

Game build_game(const map<string, string>& args) {
    ensure_allowed(args, GAME_KEYS);
    ensure_required(args, GAME_KEYS);
    i64 min_players = decode_int(args, "min_players");
    i64 max_players = decode_int(args, "max_players");
    i64 minutes = decode_int(args, "minutes");
    i64 complexity = decode_int(args, "complexity");
    i64 rating = decode_int(args, "rating");
    vector<string> themes = parse_themes(args.at("themes"));
    string ident = args.at("id");
    string name = args.at("name");
    if (!valid_token(ident, 24)) throw ProtocolError{"BAD_ARG", "id"};
    if (!valid_token(name, 40)) throw ProtocolError{"BAD_ARG", "name"};
    range_check(min_players, PLAYER_MIN, PLAYER_MAX, "min_players");
    range_check(max_players, PLAYER_MIN, PLAYER_MAX, "max_players");
    range_check(minutes, MINUTE_MIN, MINUTE_MAX, "minutes");
    range_check(complexity, COMPLEXITY_MIN, COMPLEXITY_MAX, "complexity");
    range_check(rating, RATING_MIN, RATING_MAX, "rating");
    Game game{ident, name, static_cast<int>(min_players), static_cast<int>(max_players),
              static_cast<int>(minutes), static_cast<int>(complexity), static_cast<int>(rating), themes};
    return validate_game(game);
}

Game apply_patch(const Game& game, const map<string, string>& args) {
    Game fresh = game;
    int changed = 0;
    bool bad_name = false;
    i64 min_players = game.min_players;
    i64 max_players = game.max_players;
    i64 minutes = game.minutes;
    i64 complexity = game.complexity;
    i64 rating = game.rating;
    if (args.count("name") != 0) {
        ++changed;
        fresh.name = normalized_token(args.at("name"), 40, false);
        bad_name = fresh.name.empty();
    }
    if (args.count("min_players") != 0) { ++changed; min_players = decode_int(args, "min_players"); }
    if (args.count("max_players") != 0) { ++changed; max_players = decode_int(args, "max_players"); }
    if (args.count("minutes") != 0) { ++changed; minutes = decode_int(args, "minutes"); }
    if (args.count("complexity") != 0) { ++changed; complexity = decode_int(args, "complexity"); }
    if (args.count("rating") != 0) { ++changed; rating = decode_int(args, "rating"); }
    if (args.count("themes") != 0) { ++changed; fresh.themes = parse_themes(args.at("themes")); }
    if (changed == 0) throw ProtocolError{"MISSING", "field"};
    if (bad_name) throw ProtocolError{"BAD_ARG", "name"};
    range_check(min_players, PLAYER_MIN, PLAYER_MAX, "min_players");
    range_check(max_players, PLAYER_MIN, PLAYER_MAX, "max_players");
    range_check(minutes, MINUTE_MIN, MINUTE_MAX, "minutes");
    range_check(complexity, COMPLEXITY_MIN, COMPLEXITY_MAX, "complexity");
    range_check(rating, RATING_MIN, RATING_MAX, "rating");
    fresh.min_players = static_cast<int>(min_players);
    fresh.max_players = static_cast<int>(max_players);
    fresh.minutes = static_cast<int>(minutes);
    fresh.complexity = static_cast<int>(complexity);
    fresh.rating = static_cast<int>(rating);
    return validate_game(fresh);
}

Preferences build_preferences(const map<string, string>& args) {
    vector<string> allowed{"players", "minutes", "complexity", "themes", "top"};
    ensure_allowed(args, allowed);
    ensure_required(args, vector<string>{"players", "minutes", "complexity"});
    i64 players = decode_int(args, "players");
    i64 minutes = decode_int(args, "minutes");
    i64 complexity = decode_int(args, "complexity");
    vector<string> themes = args.count("themes") != 0 ? parse_themes(args.at("themes")) : vector<string>{};
    i64 top = decode_int(args, "top", false, 5);
    range_check(players, PLAYER_MIN, PLAYER_MAX, "players");
    range_check(minutes, MINUTE_MIN, MINUTE_MAX, "minutes");
    range_check(complexity, COMPLEXITY_MIN, COMPLEXITY_MAX, "complexity");
    range_check(top, TOP_MIN, TOP_MAX, "top");
    Preferences pref;
    pref.players = static_cast<int>(players);
    pref.minutes = static_cast<int>(minutes);
    pref.complexity = static_cast<int>(complexity);
    pref.themes = themes;
    pref.top = static_cast<int>(top);
    return pref;
}
}
