#include "app.hpp"

#include <sstream>

namespace app {

static const char *NOTE_NAMES[] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

static const int MAJOR_STEPS[] = {0, 2, 4, 5, 7, 9, 11};
static const int MINOR_STEPS[] = {0, 2, 3, 5, 7, 8, 10};

static bool ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    long long sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long magnitude = 0;
    for (std::size_t index = start; index < text.size(); ++index) {
        if (!ascii_digit(text[index])) {
            return false;
        }
        magnitude = magnitude * 10 + (text[index] - '0');
        if (magnitude > 1000000) {
            return false;
        }
    }
    value = static_cast<int>(sign * magnitude);
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    if (!ascii_letter(text[0])) {
        return false;
    }
    for (std::size_t index = 1; index < text.size(); ++index) {
        char ch = text[index];
        if (!(ascii_letter(ch) || ascii_digit(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_root(const std::string &text, int &value) {
    for (int index = 0; index < 12; ++index) {
        if (text == NOTE_NAMES[index]) {
            value = index;
            return true;
        }
    }
    return false;
}

bool parse_mode(const std::string &text, int &value) {
    if (text == "MAJOR") {
        value = 0;
        return true;
    }
    if (text == "MINOR") {
        value = 1;
        return true;
    }
    return false;
}

bool parse_style(const std::string &text, int &value) {
    if (text == "THIRD") {
        value = 0;
    } else if (text == "FIFTH") {
        value = 1;
    } else if (text == "SIXTH") {
        value = 2;
    } else if (text == "OCTAVE") {
        value = 3;
    } else {
        return false;
    }
    return true;
}

bool parse_field(const std::string &text, int &value) {
    if (text == "TEMPO") {
        value = 0;
    } else if (text == "LEVEL") {
        value = 1;
    } else if (text == "ROOT") {
        value = 2;
    } else if (text == "MODE") {
        value = 3;
    } else {
        return false;
    }
    return true;
}

std::string root_name(int root) {
    return NOTE_NAMES[root];
}

std::string mode_name(int mode) {
    return mode == 0 ? "MAJOR" : "MINOR";
}

std::string style_name(int style) {
    static const char *names[] = {"THIRD", "FIFTH", "SIXTH", "OCTAVE"};
    return names[style];
}

std::string field_name(int field) {
    static const char *names[] = {"TEMPO", "LEVEL", "ROOT", "MODE"};
    return names[field];
}

bool in_scale(int pitch, int root, int mode) {
    const int *steps = mode == 0 ? MAJOR_STEPS : MINOR_STEPS;
    for (int index = 0; index < 7; ++index) {
        if ((root + steps[index]) % 12 == pitch % 12) {
            return true;
        }
    }
    return false;
}

}  // namespace app
