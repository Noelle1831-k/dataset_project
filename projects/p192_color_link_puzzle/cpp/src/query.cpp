#include "app.hpp"

string query_cell(const Game &game, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return fail_code("ARGS");
    }
    int row = 0;
    int col = 0;
    if (!parse_int_token(tokens[2], row) || !parse_int_token(tokens[3], col)) {
        return fail_code("ARG");
    }
    if (row < 1 || row > game.rows || col < 1 || col > game.cols) {
        return fail_code("RANGE");
    }
    int value = get_cell(game, row - 1, col - 1);
    string shown = value == 0 ? "." : to_string(value);
    return "CELL " + to_string(row) + " " + to_string(col) + " " + shown;
}

string query_color(const Game &game, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return fail_code("ARGS");
    }
    int value = 0;
    if (!parse_int_token(tokens[2], value)) {
        return fail_code("ARG");
    }
    if (!is_color(value)) {
        return fail_code("COLOR");
    }
    map<int, int> counts = color_counts(game);
    int found = 0;
    if (counts.find(value) != counts.end()) {
        found = counts[value];
    }
    return "COLOR " + to_string(value) + " " + to_string(found);
}

string handle_query(const Game &game, const vector<string> &tokens) {
    if (!game.initialized) {
        return fail_code("NOSTATE");
    }
    if (tokens.size() < 2) {
        return fail_code("ARGS");
    }
    string sub = to_upper(tokens[1]);
    if (sub == "CELL") {
        return query_cell(game, tokens);
    }
    if (sub == "COLOR") {
        return query_color(game, tokens);
    }
    if (sub == "FREE") {
        if (tokens.size() != 2) {
            return fail_code("ARGS");
        }
        return "FREE " + to_string(empty_count(game));
    }
    return fail_code("ARGS");
}
