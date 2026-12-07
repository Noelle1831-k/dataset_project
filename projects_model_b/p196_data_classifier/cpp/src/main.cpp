#include "common.hpp"

using namespace std;
using namespace engine;

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

static Outcome result_lines(const Result &result) {
    return {format_result(result), false};
}

static bool decode_point(const vector<string> &tokens, i64 &x, i64 &y,
                         string &error) {
    Decoded dx = decode_coord(tokens[3]);
    if (!dx.error.empty()) {
        error = dx.error;
        return false;
    }
    Decoded dy = decode_coord(tokens[4]);
    if (!dy.error.empty()) {
        error = dy.error;
        return false;
    }
    x = dx.value;
    y = dy.value;
    return true;
}

static bool parse_sample(const vector<string> &tokens, Sample &sample,
                         string &error) {
    if (!is_identifier(tokens[1]) || !is_label(tokens[2])) {
        error = "SYNTAX";
        return false;
    }
    i64 x = 0;
    i64 y = 0;
    if (!decode_point(tokens, x, y, error)) {
        return false;
    }
    sample = make_sample(tokens[1], tokens[2], x, y);
    return true;
}

static string trim_line(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(line[begin]))) {
        ++begin;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    return line.substr(begin, end - begin);
}

static Outcome dispatch(Engine &engine, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        return {tokens.size() == 1 ? vector<string>{} : vector<string>{"ERR ARGS"}, true};
    }
    if (command == "REGISTER" || command == "UPDATE" || command == "REMOVE") {
        size_t wanted = command == "REMOVE" ? 2 : 5;
        if (tokens.size() != wanted) {
            return {{"ERR ARGS"}, false};
        }
    }
    if (command == "REGISTER" || command == "UPDATE") {
        Sample sample;
        string error;
        if (!parse_sample(tokens, sample, error)) {
            return {{"ERR " + error}, false};
        }
        Result result = command == "REGISTER" ? engine.register_sample(sample)
                                              : engine.update_sample(sample);
        return result_lines(result);
    }
    if (command == "REMOVE") {
        if (!is_identifier(tokens[1])) {
            return {{"ERR SYNTAX"}, false};
        }
        return result_lines(engine.remove_sample(tokens[1]));
    }
    if (command == "TRAIN") {
        if (tokens.size() != 1) {
            return {{"ERR ARGS"}, false};
        }
        return result_lines(engine.train());
    }
    if (command == "PREDICT") {
        if (tokens.size() != 3) {
            return {{"ERR ARGS"}, false};
        }
        Decoded x = decode_coord(tokens[1]);
        Decoded y = decode_coord(tokens[2]);
        string error = x.error.empty() ? y.error : x.error;
        if (!error.empty()) {
            return {{"ERR " + error}, false};
        }
        return result_lines(engine.predict(x.value, y.value));
    }
    if (command == "LEADERBOARD") {
        if (tokens.size() > 3) {
            return {{"ERR ARGS"}, false};
        }
        int limit = 5;
        int minimum = 0;
        if (tokens.size() >= 2) {
            Decoded parsed = decode_int(tokens[1], 1, 10);
            if (!parsed.error.empty()) {
                return {{"ERR " + parsed.error}, false};
            }
            limit = static_cast<int>(parsed.value);
        }
        if (tokens.size() == 3) {
            Decoded parsed = decode_int(tokens[2], 0, 10000);
            if (!parsed.error.empty()) {
                return {{"ERR " + parsed.error}, false};
            }
            minimum = static_cast<int>(parsed.value);
        }
        return result_lines(engine.leaderboard(limit, minimum));
    }
    if (command == "ROLLBACK") {
        if (tokens.size() > 2) {
            return {{"ERR ARGS"}, false};
        }
        int steps = 1;
        if (tokens.size() == 2) {
            Decoded parsed = decode_int(tokens[1], 1, 20);
            if (!parsed.error.empty()) {
                return {{"ERR " + parsed.error}, false};
            }
            steps = static_cast<int>(parsed.value);
        }
        return result_lines(engine.rollback(steps));
    }
    return {{"ERR UNKNOWN"}, false};
}

int main() {
    Engine engine;
    string line;
    while (std::getline(cin, line)) {
        string stripped = trim_line(line);
        if (stripped.empty()) {
            continue;
        }
        Outcome outcome;
        try {
            outcome = dispatch(engine, tokenize(stripped));
        } catch (...) {
            outcome = {{"ERR INTERNAL"}, false};
        }
        for (const string &output : outcome.lines) {
            cout << output << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
