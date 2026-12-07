#include "common.hpp"

using namespace std;
using namespace engine;

static bool ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

bool engine::is_valid_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (!ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool engine::is_valid_title(const string &text) {
    if (text.empty() || text.size() > 40) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (static_cast<unsigned char>(text[i]) < 33) {
            return false;
        }
    }
    return true;
}

bool engine::is_valid_genre(const string &text) {
    return find(GENRES.begin(), GENRES.end(), text) != GENRES.end();
}

bool engine::is_valid_status(const string &text) {
    return find(STATUSES.begin(), STATUSES.end(), text) != STATUSES.end();
}

bool engine::is_valid_bpm(i64 value) {
    return value >= BPM_MIN && value <= BPM_MAX;
}

Song engine::make_song(const string &sid, const string &title,
                       const string &genre, i64 bpm) {
    Song song;
    song.sid = sid;
    song.title = title;
    song.genre = genre;
    song.bpm = bpm;
    return song;
}

bool engine::append_line(Song &song, const vector<string> &tokens, i64 letters) {
    if (tokens.empty()) {
        return false;
    }
    song.lines += 1;
    song.words += static_cast<i64>(tokens.size());
    song.letters += letters;
    for (size_t i = 0; i < tokens.size(); ++i) {
        song.freq[tokens[i]] += 1;
        if (POSITIVE_WORDS.count(tokens[i]) > 0) {
            song.pos += 1;
        } else if (NEGATIVE_WORDS.count(tokens[i]) > 0) {
            song.neg += 1;
        }
    }
    const string &last = tokens.back();
    string suffix = last.size() >= 2 ? last.substr(last.size() - 2) : last;
    if (!song.suffix.empty() && suffix == song.suffix) {
        song.rhymes += 1;
    }
    song.suffix = suffix;
    return true;
}
