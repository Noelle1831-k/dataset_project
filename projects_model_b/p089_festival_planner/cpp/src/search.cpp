#include "common.hpp"

using namespace std;
using namespace engine;

static void order_lineup(vector<size_t> &indices, const Registry &reg, const string &mode) {
    sort(indices.begin(), indices.end(), [&](size_t left_index, size_t right_index) {
        const Artist &left = reg.artists[left_index];
        const Artist &right = reg.artists[right_index];
        if (mode == "fee") {
            if (left.fee != right.fee) return left.fee < right.fee;
        } else if (mode == "draw") {
            if (left.draw != right.draw) return left.draw > right.draw;
        } else if (mode == "score") {
            i64 left_score = dom_score(left);
            i64 right_score = dom_score(right);
            if (left_score != right_score) return left_score > right_score;
        } else {
            if (left.name != right.name) return left.name < right.name;
        }
        return left.id < right.id;
    });
}

void engine::srch_print_lineup(const Registry &reg, const ParsedLine &line) {
    string mode = line.has("sort") ? line.get("sort") : "name";
    transform(mode.begin(), mode.end(), mode.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (mode != "name" && mode != "fee" && mode != "draw" && mode != "score") {
        throw Status::BadArg;
    }
    string genre;
    if (line.has("genre")) {
        genre = dom_parse_genre(line.get("genre"));
    }
    vector<size_t> indices;
    for (size_t i = 0; i < reg.artists.size(); ++i) {
        if (!line.has("genre") || reg.artists[i].genre == genre) {
            indices.push_back(i);
        }
    }
    order_lineup(indices, reg, mode);
    i64 limit = line.has("limit") ? lex_int(line, "limit", 1, static_cast<i64>(MAX_ARTISTS))
                                  : static_cast<i64>(MAX_ARTISTS);
    cout << "LINEUP count=" << indices.size() << "\n";
    i64 shown = min<i64>(limit, static_cast<i64>(indices.size()));
    for (i64 rank = 0; rank < shown; ++rank) {
        const Artist &artist = reg.artists[indices[static_cast<size_t>(rank)]];
        cout << "ROW id=" << artist.id << " name=" << artist.name
             << " genre=" << artist.genre << " fee=" << artist.fee
             << " draw=" << artist.draw << " status="
             << (artist.active ? "active" : "inactive")
             << " score=" << dom_score(artist) << "\n";
    }
}

void engine::srch_print_leaderboard(const Registry &reg, const ParsedLine &line) {
    vector<size_t> indices = reg_active_indices(reg);
    sort(indices.begin(), indices.end(), [&](size_t left_index, size_t right_index) {
        const Artist &left = reg.artists[left_index];
        const Artist &right = reg.artists[right_index];
        i64 left_score = dom_score(left);
        i64 right_score = dom_score(right);
        if (left_score != right_score) return left_score > right_score;
        if (left.draw != right.draw) return left.draw > right.draw;
        return left.id < right.id;
    });
    i64 limit = line.has("limit") ? lex_int(line, "limit", 1, static_cast<i64>(MAX_ARTISTS)) : 10;
    cout << "LEADERBOARD count=" << indices.size() << "\n";
    i64 shown = min<i64>(limit, static_cast<i64>(indices.size()));
    for (i64 rank = 0; rank < shown; ++rank) {
        const Artist &artist = reg.artists[indices[static_cast<size_t>(rank)]];
        cout << "RANK rank=" << rank + 1 << " id=" << artist.id
             << " score=" << dom_score(artist) << " draw=" << artist.draw
             << " fee=" << artist.fee << "\n";
    }
}
