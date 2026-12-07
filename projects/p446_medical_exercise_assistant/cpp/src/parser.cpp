#include "app.hpp"

using namespace std;

vector<string> split_line(const string& line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const string& text, int low, int high, int& value) {
    if (text.empty() || text[0] == '+') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        if (text.size() == 1) {
            return false;
        }
        negative = true;
        index = 1;
    }
    long long number = 0;
    for (size_t pos = index; pos < text.size(); ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 1000000000LL) {
            return false;
        }
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool valid_word(const string& text, int maximum) {
    if (text.empty() || static_cast<int>(text.size()) > maximum) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_condition(const string& text) {
    return text == "CARDIAC" || text == "ORTHO" || text == "NEURO" ||
           text == "PULMONARY" || text == "METABOLIC";
}

bool parse_exercise(const vector<string>& tokens, Exercise& exercise) {
    if (tokens.size() != 7) {
        return false;
    }
    int id = 0;
    int difficulty = 0;
    int reps = 0;
    int minutes = 0;
    if (!parse_integer(tokens[1], 1, 1000000, id) ||
        !valid_word(tokens[2], 32) || !valid_condition(tokens[3]) ||
        !parse_integer(tokens[4], 1, 5, difficulty) ||
        !parse_integer(tokens[5], 1, 500, reps) ||
        !parse_integer(tokens[6], 1, 120, minutes)) {
        return false;
    }
    exercise.id = id;
    exercise.name = tokens[2];
    exercise.condition = tokens[3];
    exercise.difficulty = difficulty;
    exercise.target_reps = reps;
    exercise.target_minutes = minutes;
    return true;
}
