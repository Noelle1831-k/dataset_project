#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> GENRES = {"rock", "pop", "jazz", "electronic", "folk", "hiphop"};

static bool valid_token(const string &token) {
    if (token.empty() || token.size() > 20) {
        return false;
    }
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

string engine::dom_parse_genre(const string &raw) {
    string genre = raw;
    transform(genre.begin(), genre.end(), genre.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (GENRES.find(genre) == GENRES.end()) {
        throw Status::BadArg;
    }
    return genre;
}

bool engine::dom_parse_status(const string &raw, bool &active) {
    string status = raw;
    transform(status.begin(), status.end(), status.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (status == "active") {
        active = true;
        return true;
    }
    if (status == "inactive") {
        active = false;
        return true;
    }
    return false;
}

Artist engine::dom_make_artist(const string &id, const string &name,
                               const string &genre, i64 fee, i64 draw) {
    if (!valid_token(id) || !valid_token(name) || fee < 0 || draw < 0) {
        throw Status::BadArg;
    }
    Artist artist;
    artist.id = id;
    artist.name = name;
    artist.genre = dom_parse_genre(genre);
    artist.fee = fee;
    artist.draw = draw;
    artist.active = true;
    return artist;
}

i64 engine::dom_score(const Artist &artist) {
    return (artist.draw * 1000) / (artist.fee + 1);
}

i64 engine::dom_clamp(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
