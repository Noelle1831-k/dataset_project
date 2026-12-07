#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const map<string, int> NOTES = {
    {"C", 0}, {"C#", 1}, {"DB", 1}, {"D", 2}, {"D#", 3}, {"EB", 3},
    {"E", 4}, {"F", 5}, {"F#", 6}, {"GB", 6}, {"G", 7}, {"G#", 8},
    {"AB", 8}, {"A", 9}, {"A#", 10}, {"BB", 10}, {"B", 11},
};
const int MOVEMENT[12] = {0, 4, 3, 1, 2, 1, 4, 0, 3, 1, 2, 4};
} // namespace

Note engine::decodeNote(const string &raw) {
    if (raw.size() != 1 && raw.size() != 2) {
        throw EngineError("BAD_ARG");
    }
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(raw[0])));
    if (string("ABCDEFG").find(letter) == string::npos) {
        throw EngineError("BAD_ARG");
    }
    string name(1, letter);
    if (raw.size() == 2) {
        if (raw[1] != '#' && raw[1] != 'b') {
            throw EngineError("BAD_ARG");
        }
        name += raw[1];
    }
    string upper = name;
    transform(upper.begin(), upper.end(), upper.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    auto found = NOTES.find(upper);
    if (found == NOTES.end()) {
        throw EngineError("BAD_ARG");
    }
    return Note{name, found->second};
}

bool engine::validId(const string &ident) {
    if (ident.empty() || ident.size() > 24) {
        return false;
    }
    auto alpha = [](char ch) {
        return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
    };
    if (!alpha(ident[0])) {
        return false;
    }
    for (size_t index = 1; index < ident.size(); ++index) {
        char ch = ident[index];
        bool digit = ch >= '0' && ch <= '9';
        if (!(digit || alpha(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool engine::qualityValid(const string &quality) {
    static const set<string> VALID = {"maj", "min", "7", "maj7", "min7", "dim", "aug"};
    return VALID.find(quality) != VALID.end();
}

int engine::qualityWeight(const string &quality) {
    static const map<string, int> WEIGHTS = {
        {"maj", 0}, {"min", 1}, {"7", 2}, {"maj7", 2}, {"min7", 2}, {"dim", 4}, {"aug", 5},
    };
    auto found = WEIGHTS.find(quality);
    return found == WEIGHTS.end() ? -1 : found->second;
}

const vector<string> &engine::qualityOrder() {
    static const vector<string> ORDER = {"maj", "min", "dim", "aug", "7", "maj7", "min7"};
    return ORDER;
}

string engine::chordText(const Chord &chord) {
    return chord.root + ":" + chord.quality;
}

string engine::progressionText(const vector<Chord> &chords) {
    string text;
    for (size_t index = 0; index < chords.size(); ++index) {
        if (index != 0) {
            text += ",";
        }
        text += chordText(chords[index]);
    }
    return text;
}

vector<Chord> engine::parseChords(const string &raw) {
    if (raw.empty() || raw.front() == ',' || raw.back() == ',' || raw.find(",,") != string::npos) {
        throw EngineError("BAD_ARG");
    }
    vector<Chord> chords;
    size_t start = 0;
    while (start < raw.size()) {
        size_t comma = raw.find(',', start);
        string piece = raw.substr(start, comma == string::npos ? string::npos : comma - start);
        size_t colon = piece.find(':');
        if (colon != string::npos && piece.find(':', colon + 1) != string::npos) {
            throw EngineError("BAD_ARG");
        }
        string rootText = colon == string::npos ? piece : piece.substr(0, colon);
        string quality = colon == string::npos ? "maj" : piece.substr(colon + 1);
        Note note = decodeNote(rootText);
        if (!qualityValid(quality)) {
            throw EngineError("BAD_ARG");
        }
        chords.push_back(Chord{note.name, note.pitch, quality});
        if (chords.size() > 16) {
            throw EngineError("BAD_ARG");
        }
        if (comma == string::npos) {
            break;
        }
        start = comma + 1;
    }
    if (chords.empty()) {
        throw EngineError("BAD_ARG");
    }
    return chords;
}

Track engine::buildTrack(const string &ident, const string &key,
                         const string &mode, const vector<Chord> &chords) {
    if (!validId(ident)) {
        throw EngineError("BAD_ARG");
    }
    Note root = decodeNote(key);
    if (mode != "major" && mode != "minor") {
        throw EngineError("BAD_ARG");
    }
    Track track;
    track.ident = ident;
    track.key = root.name;
    track.mode = mode;
    track.chords = chords;
    for (const Chord &chord : chords) {
        track.tension += qualityWeight(chord.quality);
    }
    for (size_t index = 1; index < chords.size(); ++index) {
        int interval = (chords[index].pitch - chords[index - 1].pitch + 12) % 12;
        track.tension += MOVEMENT[interval];
    }
    i64 length = static_cast<i64>(chords.size());
    track.complexity = min<i64>(10000, track.tension * 1000 / length);
    set<int> pitches;
    for (const Chord &chord : chords) {
        pitches.insert(chord.pitch);
    }
    track.density = static_cast<i64>(pitches.size()) * 10000 / length;
    return track;
}
