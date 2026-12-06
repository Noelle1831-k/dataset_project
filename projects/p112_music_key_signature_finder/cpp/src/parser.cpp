#include "app.hpp"

using namespace std;

static const char *NOTE_NAMES[12] = {"C",  "C#", "D",  "D#", "E",  "F",
                                    "F#", "G",  "G#", "A",  "A#", "B"};

bool parse_integer(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '-' || token[0] == '+') {
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    long long magnitude = 0;
    for (size_t index = start; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483647LL) {
            return false;
        }
    }
    if (token[0] == '-') {
        value = static_cast<int>(-magnitude);
    } else {
        value = static_cast<int>(magnitude);
    }
    return true;
}

bool parse_positive(const string &token, int &value) {
    int parsed = 0;
    if (!parse_integer(token, parsed) || parsed <= 0) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_pitch(const string &token, int &pitch) {
    int numeric = 0;
    if (parse_integer(token, numeric)) {
        if (numeric < 0 || numeric > 11) {
            return false;
        }
        pitch = numeric;
        return true;
    }
    if (token.size() < 1 || token.size() > 2) {
        return false;
    }
    char letter = token[0];
    if (letter >= 'a' && letter <= 'z') {
        letter = static_cast<char>(letter - 32);
    }
    int base = 0;
    if (letter == 'C') {
        base = 0;
    } else if (letter == 'D') {
        base = 2;
    } else if (letter == 'E') {
        base = 4;
    } else if (letter == 'F') {
        base = 5;
    } else if (letter == 'G') {
        base = 7;
    } else if (letter == 'A') {
        base = 9;
    } else if (letter == 'B') {
        base = 11;
    } else {
        return false;
    }
    if (token.size() == 2) {
        char accidental = token[1];
        if (accidental == '#') {
            base += 1;
        } else if (accidental == 'b' || accidental == 'B') {
            base -= 1;
        } else {
            return false;
        }
    }
    pitch = ((base % 12) + 12) % 12;
    return true;
}

bool parse_notes(const vector<string> &tokens, vector<int> &notes) {
    if (tokens.size() < 1 || tokens.size() > 12) {
        return false;
    }
    notes.clear();
    for (const string &token : tokens) {
        int pitch = 0;
        if (!parse_pitch(token, pitch)) {
            notes.clear();
            return false;
        }
        notes.push_back(pitch);
    }
    return true;
}

string pitch_name(int pitch) {
    if (pitch < 0 || pitch > 11) {
        return "?";
    }
    return NOTE_NAMES[pitch];
}
