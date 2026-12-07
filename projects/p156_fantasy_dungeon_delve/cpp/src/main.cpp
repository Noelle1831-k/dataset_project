#include "app.hpp"

using namespace std;

vector<string> execute(Game &game, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "INIT") {
        if (tokens.size() != 4) {
            return {"ERR SYNTAX"};
        }
        long long gold = 0;
        long long hp = 0;
        long long capacity = 0;
        if (!parse_int(tokens[1], gold) || !parse_int(tokens[2], hp) || !parse_int(tokens[3], capacity)) {
            return {"ERR SYNTAX"};
        }
        if (gold < 0 || gold > 1000000000LL || hp < 1 || hp > 1000000000LL
            || capacity < 1 || capacity > 1000) {
            return {"ERR DOMAIN"};
        }
        reset_game(game, static_cast<int>(gold), static_cast<int>(hp), static_cast<int>(capacity));
        return {"OK INIT"};
    }
    if (command == "ADD") {
        if (tokens.size() != 5 || !is_identifier(tokens[1])) {
            return {"ERR SYNTAX"};
        }
        long long depth = 0;
        long long threat = 0;
        long long reward = 0;
        if (!parse_int(tokens[2], depth) || !parse_int(tokens[3], threat) || !parse_int(tokens[4], reward)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(depth, 1, 100) || !in_range(threat, 1, 1000) || !in_range(reward, 0, 100000)) {
            return {"ERR DOMAIN"};
        }
        return {add_room(game, tokens[1], static_cast<int>(depth), static_cast<int>(threat), static_cast<int>(reward))};
    }
    if (command == "UPDATE") {
        if (tokens.size() != 4 || !is_identifier(tokens[1])) {
            return {"ERR SYNTAX"};
        }
        long long threat = 0;
        long long reward = 0;
        if (!parse_int(tokens[2], threat) || !parse_int(tokens[3], reward)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(threat, 1, 1000) || !in_range(reward, 0, 100000)) {
            return {"ERR DOMAIN"};
        }
        return {update_room(game, tokens[1], static_cast<int>(threat), static_cast<int>(reward))};
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2 || !is_identifier(tokens[1])) {
            return {"ERR SYNTAX"};
        }
        return {remove_room_command(game, tokens[1])};
    }
    if (command == "DELVE") {
        if (tokens.size() != 3 || !is_identifier(tokens[1])) {
            return {"ERR SYNTAX"};
        }
        long long power = 0;
        if (!parse_int(tokens[2], power)) {
            return {"ERR SYNTAX"};
        }
        if (power < 0 || power > 1000000000LL) {
            return {"ERR DOMAIN"};
        }
        return {delve(game, tokens[1], power)};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR SYNTAX"};
        }
        return {undo(game)};
    }
    if (command == "QUERY") {
        vector<string> args(tokens.begin() + 1, tokens.end());
        return query_rooms(game, args);
    }
    if (command == "RANK") {
        if (tokens.size() != 2) {
            return {"ERR SYNTAX"};
        }
        long long limit = 0;
        if (!parse_int(tokens[1], limit)) {
            return {"ERR SYNTAX"};
        }
        if (limit < 1 || limit > 1000) {
            return {"ERR DOMAIN"};
        }
        return rank_rooms(game, static_cast<int>(limit));
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR SYNTAX"};
        }
        return {build_stats(game)};
    }
    return {"ERR SYNTAX"};
}

int main() {
    Game game = new_game();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        for (char &ch : tokens[0]) {
            if (ch >= 'a' && ch <= 'z') {
                ch = static_cast<char>(ch - 32);
            }
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> output = execute(game, tokens);
        for (const string &text : output) {
            cout << text << "\n";
        }
    }
    return 0;
}
