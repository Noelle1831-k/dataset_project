#include "common.hpp"
namespace engine {
using namespace std;

static const vector<string> kGenres = {"pop", "rock", "hiphop", "jazz", "electronic", "classical"};
static const vector<string> kMoods = {"happy", "sad", "energetic", "calm", "focus"};

bool dom_genre(const string& value) {
    return find(kGenres.begin(), kGenres.end(), value) != kGenres.end();
}

bool dom_mood(const string& value) {
    return find(kMoods.begin(), kMoods.end(), value) != kMoods.end();
}

static bool dom_identifier(const string& value) {
    if (value.empty() || value.size() > 24) return false;
    for (char character : value) {
        bool alpha = (character >= 'a' && character <= 'z') ||
                     (character >= 'A' && character <= 'Z') ||
                     (character >= '0' && character <= '9');
        if (!alpha && character != '_' && character != '-') return false;
    }
    return true;
}

static bool dom_label(const string& value) {
    if (value.empty() || value.size() > 32) return false;
    for (char character : value) {
        if (character == '|' || character == '=' || character == ' ' || character == '\t') {
            return false;
        }
    }
    return true;
}

i64 Song::score() const {
    i64 gap = bpm - 120;
    if (gap < 0) gap = -gap;
    return rating * 3 + energy + (100 - gap);
}

string Song::row() const {
    return id + " " + title + " " + artist + " " + genre + " " + mood + " " +
           to_string(bpm) + " " + to_string(duration) + " " + to_string(energy) + " " +
           to_string(rating);
}

Song dom_checked(const Song& song) {
    if (!dom_identifier(song.id)) throw EngineError("BAD_ARG");
    if (!dom_label(song.title) || !dom_label(song.artist)) throw EngineError("BAD_ARG");
    if (!dom_genre(song.genre) || !dom_mood(song.mood)) throw EngineError("BAD_ARG");
    if (song.bpm < 40 || song.bpm > 200 || song.duration < 10 || song.duration > 600) {
        throw EngineError("BAD_ARG");
    }
    if (song.energy < 0 || song.energy > 100 || song.rating < 0 || song.rating > 100) {
        throw EngineError("BAD_ARG");
    }
    return song;
}

Song dom_edit(const Song& song, const string& field, const string& value) {
    if (field == "title" || field == "artist") {
        if (!dom_label(value)) throw EngineError("BAD_ARG");
    } else if (field == "genre") {
        if (!dom_genre(value)) throw EngineError("BAD_ARG");
    } else if (field == "mood") {
        if (!dom_mood(value)) throw EngineError("BAD_ARG");
    } else {
        throw EngineError("BAD_ARG");
    }
    Song changed = song;
    if (field == "title") changed.title = value;
    if (field == "artist") changed.artist = value;
    if (field == "genre") changed.genre = value;
    if (field == "mood") changed.mood = value;
    return changed;
}

Song dom_edit(const Song& song, const string& field, i64 value) {
    if (field == "bpm" && (value < 40 || value > 200)) throw EngineError("BAD_ARG");
    if (field == "duration" && (value < 10 || value > 600)) throw EngineError("BAD_ARG");
    if ((field == "energy" || field == "rating") && (value < 0 || value > 100)) {
        throw EngineError("BAD_ARG");
    }
    Song changed = song;
    if (field == "bpm") changed.bpm = value;
    else if (field == "duration") changed.duration = value;
    else if (field == "energy") changed.energy = value;
    else if (field == "rating") changed.rating = value;
    else throw EngineError("BAD_ARG");
    return changed;
}
}

