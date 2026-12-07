#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

static const int S_THEME = 1;
static const int S_PLAYERS = 2;
static const int S_CXMAX = 3;
static const int S_DURMAX = 4;
static const int S_RATINGMIN = 5;

static int search_mode(const string &token) {
    if (token == "theme") {
        return S_THEME;
    }
    if (token == "players") {
        return S_PLAYERS;
    }
    if (token == "cxmax") {
        return S_CXMAX;
    }
    if (token == "durmax") {
        return S_DURMAX;
    }
    if (token == "ratingmin") {
        return S_RATINGMIN;
    }
    return 0;
}

bool search_matches(const Game &game, int mode, const string &needle, int bound) {
    if (mode == S_THEME) {
        return game.theme == needle;
    }
    if (mode == S_PLAYERS) {
        return game.minp <= bound && bound <= game.maxp;
    }
    if (mode == S_CXMAX) {
        return game.cx <= bound;
    }
    if (mode == S_DURMAX) {
        return game.dur <= bound;
    }
    if (mode == S_RATINGMIN) {
        return game.rating >= bound;
    }
    return false;
}

static bool row_before(const Game &left, const Game &right) {
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    return left.id < right.id;
}

vector<string> cmd_search(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR BAD_ARGS");
        return lines;
    }
    int mode = search_mode(tokens[1]);
    if (mode == 0) {
        lines.push_back("ERR BAD_FIELD");
        return lines;
    }
    string needle = tokens[2];
    int bound = 0;
    if (mode == S_THEME) {
        if (!is_word(needle, static_cast<size_t>(MAX_THEME_LEN))) {
            lines.push_back("ERR BAD_VALUE");
            return lines;
        }
    } else if (!parse_int_strict(needle, bound)) {
        lines.push_back("ERR BAD_VALUE");
        return lines;
    }
    vector<Game> hits;
    for (size_t i = 0; i < store.games.size(); i += 1) {
        if (search_matches(store.games[i], mode, needle, bound)) {
            hits.push_back(store.games[i]);
        }
    }
    sort(hits.begin(), hits.end(), row_before);
    lines.push_back("SEARCH " + to_string(hits.size()));
    for (size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(hits[i].id + " " + hits[i].name + " " + to_string(hits[i].rating) +
                        " " + to_string(hits[i].cx) + " " + to_string(hits[i].dur));
    }
    return lines;
}
