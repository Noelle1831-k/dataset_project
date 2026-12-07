// Line tokenizer plus chord, identifier and integer argument parsers.

#include "app.hpp"

static const char *ROMANS[7] = {"I", "II", "III", "IV", "V", "VI", "VII"};
static const char *KEYS[12] = {"C", "Db", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"};
static const char *MODES[2] = {"major", "minor"};
static const char *EXTS[7] = {"", "7", "9", "6", "sus4", "dim", "aug"};
static const int EXT_WEIGHT[7] = {0, 30, 55, 10, 20, 40, 50};
static const char *ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

bool parseInteger(const std::string &tok, int &out) {
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
    }
    if (start >= tok.size()) {
        return false;
    }
    for (size_t i = start; i < tok.size(); ++i) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    out = atoi(tok.c_str());
    return true;
}

bool validId(const std::string &tok) {
    if (tok.empty() || tok.size() > (size_t)MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < tok.size(); ++i) {
        if (std::string(ID_CHARS).find(tok[i]) == std::string::npos) {
            return false;
        }
    }
    return true;
}

std::string lowerRoman(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'A' && out[i] <= 'Z') {
            out[i] = (char)(out[i] + 32);
        }
    }
    return out;
}

bool parseKey(const std::string &tok, std::string &out) {
    for (int i = 0; i < 12; ++i) {
        if (tok == KEYS[i]) {
            out = tok;
            return true;
        }
    }
    return false;
}

bool parseMode(const std::string &tok, std::string &out) {
    for (int i = 0; i < 2; ++i) {
        if (tok == MODES[i]) {
            out = tok;
            return true;
        }
    }
    return false;
}

int extWeight(int ext) {
    if (ext < 0 || ext > 6) {
        return 0;
    }
    return EXT_WEIGHT[ext];
}

bool parseChord(const std::string &tok, Chord &out) {
    if (tok.empty()) {
        return false;
    }
    std::string body = tok;
    int bass = 0;
    size_t slash = tok.find('/');
    if (slash != std::string::npos) {
        body = tok.substr(0, slash);
        if (!parseInteger(tok.substr(slash + 1), bass)) {
            return false;
        }
        if (bass < 1 || bass > BASS_MAX) {
            return false;
        }
    }
    std::string roman = "";
    bool minor = false;
    bool found = false;
    for (int i = 6; i >= 0; --i) {
        std::string upper = ROMANS[i];
        std::string lower = lowerRoman(upper);
        if (body.compare(0, upper.size(), upper) == 0) {
            roman = upper;
            minor = false;
            found = true;
            break;
        }
        if (body.compare(0, lower.size(), lower) == 0) {
            roman = lower;
            minor = true;
            found = true;
            break;
        }
    }
    if (!found) {
        return false;
    }
    std::string rest = body.substr(roman.size());
    int ext = -1;
    for (int k = 0; k < 7; ++k) {
        if (rest == EXTS[k]) {
            ext = k;
            break;
        }
    }
    if (ext < 0) {
        return false;
    }
    if (ext == 5) {
        minor = true;
    }
    int deg = -1;
    for (int d = 0; d < 7; ++d) {
        if (roman == ROMANS[d] || roman == lowerRoman(ROMANS[d])) {
            deg = d;
            break;
        }
    }
    if (deg < 0) {
        return false;
    }
    out.deg = deg;
    out.minor = minor;
    out.ext = ext;
    out.bass = bass;
    return true;
}

std::string renderChord(const Chord &ch) {
    std::string roman = ROMANS[ch.deg];
    if (ch.minor) {
        roman = lowerRoman(roman);
    }
    std::string text = roman + EXTS[ch.ext];
    if (ch.bass > 0) {
        text = text + "/" + std::to_string(ch.bass);
    }
    return text;
}

bool splitChords(const std::string &tok, std::vector<Chord> &out) {
    out.clear();
    if (tok.empty()) {
        return false;
    }
    size_t start = 0;
    while (true) {
        size_t comma = tok.find(',', start);
        std::string part = tok.substr(start, comma - start);
        Chord ch;
        if (!parseChord(part, ch)) {
            out.clear();
            return false;
        }
        out.push_back(ch);
        if (comma == std::string::npos) {
            break;
        }
        start = comma + 1;
    }
    return !out.empty();
}
