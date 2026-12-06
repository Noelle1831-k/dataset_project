#include "app.hpp"

using namespace std;

vector<string> cmd_init(Game &game, const vector<string> &tokens) {
    vector<string> lines;
    if (!arity(tokens, 2)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int count = 0;
    if (!parse_int(tokens[1], 1, 8, count)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (game.ready) {
        lines.push_back("ERR STATE");
        return lines;
    }
    game.begin(count);
    lines.push_back("OK INIT " + to_string(count));
    return lines;
}

static void capture(const Player &player, const string &kind, UndoEntry &entry) {
    entry.kind = kind;
    entry.pid = player.pid;
    entry.coins = player.coins;
    entry.wood = player.wood;
    entry.stone = player.stone;
    entry.vp = player.vp;
}

vector<string> cmd_set(Game &game, const vector<string> &tokens) {
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (!arity(tokens, 4)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string pid;
    if (!parse_pid(tokens[1], pid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string field = lower_token(tokens[2]);
    int value = 0;
    bool valid = parse_int(tokens[3], 0, 1000, value);
    Player *player = game.find(pid);
    if (player == NULL) {
        lines.push_back("ERR NO_PLAYER");
        return lines;
    }
    if (!is_field(field)) {
        lines.push_back("ERR BAD_FIELD");
        return lines;
    }
    if (!valid) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    UndoEntry entry;
    capture(*player, "set", entry);
    game.record(entry);
    if (field == "coins") {
        player->coins = value;
    } else if (field == "wood") {
        player->wood = value;
    } else if (field == "stone") {
        player->stone = value;
    } else {
        player->vp = value;
    }
    game.sets += 1;
    lines.push_back("OK SET " + pid + " " + field + " " + to_string(value));
    return lines;
}

int affordable(const Player &player, const string &action) {
    if (action == "BUILD") {
        return player.wood < player.stone ? player.wood : player.stone;
    }
    if (action == "TRADE") {
        return player.coins / 2;
    }
    if (action == "RECRUIT") {
        return player.coins / 3;
    }
    if (action == "EXPAND") {
        int by_coins = player.coins / 4;
        return by_coins < player.wood ? by_coins : player.wood;
    }
    return 0;
}

bool can_pay(const Player &player, const string &action, int amount) {
    if (amount <= 0) {
        return false;
    }
    return affordable(player, action) >= amount;
}

void apply_action(Player &player, const string &action, int amount) {
    if (action == "BUILD") {
        player.wood -= amount;
        player.stone -= amount;
        player.vp += amount * 2;
    } else if (action == "TRADE") {
        player.coins -= amount * 2;
        player.wood += amount;
        player.stone += amount;
    } else if (action == "RECRUIT") {
        player.coins -= amount * 3;
        player.vp += amount;
    } else if (action == "EXPAND") {
        player.coins -= amount * 4;
        player.wood -= amount;
        player.vp += amount * 5;
    }
}

vector<string> cmd_move(Game &game, const vector<string> &tokens) {
    vector<string> lines;
    if (!game.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (!arity(tokens, 4)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string pid;
    if (!parse_pid(tokens[1], pid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string action = upper_token(tokens[2]);
    int amount = 0;
    bool valid = parse_int(tokens[3], 1, 20, amount);
    Player *player = game.find(pid);
    if (player == NULL) {
        lines.push_back("ERR NO_PLAYER");
        return lines;
    }
    if (!is_action(action)) {
        lines.push_back("ERR BAD_ACTION");
        return lines;
    }
    if (!valid) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (!can_pay(*player, action, amount)) {
        lines.push_back("ERR INSUFFICIENT");
        return lines;
    }
    UndoEntry entry;
    capture(*player, "move", entry);
    game.record(entry);
    apply_action(*player, action, amount);
    game.moves += 1;
    game.action_counts[action_index(action)] += 1;
    string body = "OK MOVE " + pid + " " + action + " " + to_string(amount);
    body += " " + to_string(player->vp) + " " + to_string(player->coins);
    body += " " + to_string(player->wood) + " " + to_string(player->stone);
    lines.push_back(body);
    return lines;
}
