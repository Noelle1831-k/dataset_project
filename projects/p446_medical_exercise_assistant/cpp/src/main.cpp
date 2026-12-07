#include "app.hpp"

using namespace std;

vector<string> route_command(Store& store, const vector<string>& tokens) {
    vector<string> output;
    string command = tokens[0];
    if (command == "ADD") {
        Exercise exercise;
        if (!parse_exercise(tokens, exercise)) {
            output.push_back("ERR INVALID");
            return output;
        }
        output.push_back(add_exercise(store, exercise));
        return output;
    }
    if (command == "UPDATE") {
        int exercise_id = 0;
        int difficulty = 0;
        int reps = 0;
        int minutes = 0;
        if (tokens.size() != 5 ||
            !parse_integer(tokens[1], 1, 1000000, exercise_id) ||
            !parse_integer(tokens[2], 1, 5, difficulty) ||
            !parse_integer(tokens[3], 1, 500, reps) ||
            !parse_integer(tokens[4], 1, 120, minutes)) {
            output.push_back("ERR INVALID");
            return output;
        }
        output.push_back(update_exercise(store, exercise_id, difficulty, reps, minutes));
        return output;
    }
    if (command == "DELETE") {
        int exercise_id = 0;
        if (tokens.size() != 2 || !parse_integer(tokens[1], 1, 1000000, exercise_id)) {
            output.push_back("ERR INVALID");
            return output;
        }
        output.push_back(delete_exercise(store, exercise_id));
        return output;
    }
    if (command == "PRESCRIBE") {
        int exercise_id = 0;
        int weekly = 0;
        if (tokens.size() != 4 || !valid_word(tokens[1]) ||
            !parse_integer(tokens[2], 1, 1000000, exercise_id) ||
            !parse_integer(tokens[3], 1, 21, weekly)) {
            output.push_back("ERR INVALID");
            return output;
        }
        output.push_back(prescribe(store, tokens[1], exercise_id, weekly));
        return output;
    }
    if (command == "LOG") {
        int exercise_id = 0;
        int reps = 0;
        int minutes = 0;
        if (tokens.size() != 5 || !valid_word(tokens[1]) ||
            !parse_integer(tokens[2], 1, 1000000, exercise_id) ||
            !parse_integer(tokens[3], 0, 1000, reps) ||
            !parse_integer(tokens[4], 0, 600, minutes)) {
            output.push_back("ERR INVALID");
            return output;
        }
        output.push_back(log_session(store, tokens[1], exercise_id, reps, minutes));
        return output;
    }
    if (command == "LIST") {
        if (tokens.size() == 1) {
            return list_exercises(store, "");
        }
        if (tokens.size() == 2 && valid_condition(tokens[1])) {
            return list_exercises(store, tokens[1]);
        }
        output.push_back("ERR INVALID");
        return output;
    }
    if (command == "RANK") {
        if (tokens.size() != 2 || !valid_word(tokens[1])) {
            output.push_back("ERR INVALID");
            return output;
        }
        RankResult result = rank_patient(store, tokens[1]);
        return result.error.empty() ? result.lines : vector<string>{result.error};
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            output.push_back("ERR INVALID");
            return output;
        }
        output.push_back(stats_line(store));
        return output;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            output.push_back("ERR INVALID");
            return output;
        }
        string action = history_undo(store);
        output.push_back(action.empty() ? "ERR NO_HISTORY" : "OK UNDO " + action);
        return output;
    }
    output.push_back("ERR INVALID");
    return output;
}

int main() {
    Store store;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> lines = route_command(store, tokens);
        for (size_t i = 0; i < lines.size(); ++i) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}
