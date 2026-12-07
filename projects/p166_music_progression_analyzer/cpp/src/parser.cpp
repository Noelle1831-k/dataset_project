#include "app.hpp"
#include <cstring>

namespace {

const char *NOTE_LETTERS = "CDEFGAB";
const int NOTE_BASES[7] = {0, 2, 4, 5, 7, 9, 11};
const char *NOTE_NAMES[12] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};
const char *QUALITY_NAMES[7] = {"maj", "min", "dim", "aug", "dom7", "min7", "maj7"};

bool isWordChar(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

}

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t')) {
            i += 1;
        }
        std::size_t start = i;
        while (i < line.size() && line[i] != ' ' && line[i] != '\t') {
            i += 1;
        }
        if (i > start) {
            tokens.push_back(line.substr(start, i - start));
        }
    }
    return tokens;
}

bool parseIntStrict(const std::string &token, long long &out) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    std::size_t start = 0;
    long long sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t i = start; i < token.size(); i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        value = value * 10 + (token[i] - '0');
    }
    out = sign * value;
    return true;
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 16 || token == "ALL") {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        if (!isWordChar(token[i])) {
            return false;
        }
    }
    return true;
}

int parseNote(const std::string &token) {
    if (token.empty() || token.size() > 2) {
        return -1;
    }
    const char *found = std::strchr(NOTE_LETTERS, token[0]);
    if (found == nullptr) {
        return -1;
    }
    int pc = NOTE_BASES[found - NOTE_LETTERS];
    if (token.size() == 2) {
        if (token[1] == '#') {
            pc += 1;
        } else if (token[1] == 'b') {
            pc -= 1;
        } else {
            return -1;
        }
    }
    return (pc % 12 + 12) % 12;
}

std::string noteName(int pc) {
    return NOTE_NAMES[(pc % 12 + 12) % 12];
}

bool parseChord(const std::string &token, Chord &out) {
    if (token.empty()) {
        return false;
    }
    std::size_t colon = token.find(':');
    if (colon != std::string::npos && token.find(':', colon + 1) != std::string::npos) {
        return false;
    }
    std::string note = token;
    std::string quality = "maj";
    if (colon != std::string::npos) {
        note = token.substr(0, colon);
        quality = token.substr(colon + 1);
    }
    int qual = -1;
    for (int i = 0; i < 7; i += 1) {
        if (quality == QUALITY_NAMES[i]) {
            qual = i;
            break;
        }
    }
    if (qual < 0) {
        return false;
    }
    int pc = parseNote(note);
    if (pc < 0) {
        return false;
    }
    out.pc = pc;
    out.qual = qual;
    return true;
}

std::string canonicalChord(const Chord &chord) {
    return noteName(chord.pc) + ":" + QUALITY_NAMES[chord.qual];
}
