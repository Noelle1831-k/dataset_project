#include "app.hpp"

vector<string> dispatch(Game &game, const vector<string> &tokens) {
    string command = to_upper(tokens[0]);
    if (command == "INIT") {
        return vector<string>{init_game(game, tokens)};
    }
    if (command == "ADD") {
        return vector<string>{add_block(game, tokens)};
    }
    if (command == "LINK") {
        return vector<string>{link_blocks(game, tokens)};
    }
    if (command == "UNDO") {
        return vector<string>{history_undo(game, tokens)};
    }
    if (command == "QUERY") {
        return vector<string>{handle_query(game, tokens)};
    }
    if (command == "RANK") {
        return rank_links(game, tokens);
    }
    if (command == "STATS") {
        return handle_stats(game, tokens);
    }
    return vector<string>{fail_code("UNKNOWN")};
}

int main(void) {
    Game game = create_game();
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens;
        if (!tokenize_line(raw, tokens)) {
            continue;
        }
        if (to_upper(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> output = dispatch(game, tokens);
        for (size_t i = 0; i < output.size(); i += 1) {
            cout << output[i] << "\n";
        }
    }
    return 0;
}
