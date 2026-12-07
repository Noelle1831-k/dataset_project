#include "app.hpp"

#include <cctype>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::string uppercase(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}

void report_error(const std::string &code) {
    std::cout << "ERR " << code << "\n";
}

std::string do_init(const std::vector<std::string> &tokens, GameState &next) {
    if (tokens.size() != 5) {
        return "ARGS";
    }
    int values[4];
    for (int index = 0; index < 4; index += 1) {
        if (!parser::parse_bounded(tokens[index + 1], -1000, 1000, values[index])) {
            return "SYNTAX";
        }
    }
    if (values[0] < 10 || values[0] > 1000 || values[1] < 10 || values[1] > 1000) {
        return "DOMAIN";
    }
    if (values[2] < 0 || values[2] > 50 || values[3] < 1 || values[3] > 10) {
        return "DOMAIN";
    }
    next = mutations::init_game(values[0], values[1], values[2], values[3]);
    return "";
}

std::string do_spawn(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        return "ARGS";
    }
    char kind = '?';
    std::string entity_id;
    int x_value = 0;
    int y_value = 0;
    int hp = 0;
    int threat = 0;
    if (!parser::parse_kind(tokens[1], kind) || !parser::parse_id(tokens[2], entity_id)) {
        return "SYNTAX";
    }
    if (!parser::parse_coord(tokens[3], x_value) || !parser::parse_coord(tokens[4], y_value)) {
        return "SYNTAX";
    }
    if (!parser::parse_bounded(tokens[5], 1, 100, hp) ||
        !parser::parse_bounded(tokens[6], 0, 20, threat)) {
        return "SYNTAX";
    }
    std::string code = mutations::spawn(state, kind, entity_id, x_value, y_value, hp, threat);
    if (!code.empty()) {
        return code;
    }
    std::cout << "OK SPAWN " << entity_id << " kind=" << kind
              << " count=" << state.entities.size() << "\n";
    return "";
}

std::string do_fire(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ARGS";
    }
    std::string entity_id;
    int power = 0;
    if (!parser::parse_id(tokens[1], entity_id) || !parser::parse_bounded(tokens[2], 1, 5, power)) {
        return "SYNTAX";
    }
    FireResult result = mutations::fire(state, entity_id, power);
    if (!result.ok) {
        return result.err;
    }
    std::cout << "FIRE " << entity_id << " damage=" << result.damage
              << " hp=" << result.hp << " killed=" << (result.killed ? "1" : "0")
              << " energy=" << state.ship.energy << " score=" << state.score
              << " tick=" << state.tick << "\n";
    return "";
}

std::string do_move(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ARGS";
    }
    int dx = 0;
    int dy = 0;
    if (!parser::parse_step(tokens[1], dx) || !parser::parse_step(tokens[2], dy)) {
        return "SYNTAX";
    }
    if (dx == 0 && dy == 0) {
        return "ARGS";
    }
    MoveResult result = mutations::move(state, dx, dy);
    if (!result.ok) {
        return result.err;
    }
    std::string collected = result.collected ? result.collected_id : "none";
    std::cout << "MOVE x=" << result.x << " y=" << result.y
              << " hull=" << state.ship.hull << " shield=" << state.ship.shield
              << " energy=" << state.ship.energy << " tick=" << state.tick
              << " collect=" << collected << "\n";
    return "";
}

std::string do_shield(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ARGS";
    }
    int amount = 0;
    if (!parser::parse_bounded(tokens[1], 1, 20, amount)) {
        return "SYNTAX";
    }
    std::string code = mutations::raise_shield(state, amount);
    if (!code.empty()) {
        return code;
    }
    std::cout << "SHIELD shield=" << state.ship.shield
              << " energy=" << state.ship.energy << " hull=" << state.ship.hull
              << " tick=" << state.tick << "\n";
    return "";
}

std::string do_undo(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ARGS";
    }
    int amount = 0;
    if (!parser::parse_bounded(tokens[1], 1, 64, amount)) {
        return "SYNTAX";
    }
    std::string code = history::undo(state, amount);
    if (!code.empty()) {
        return code;
    }
    std::cout << "UNDO n=" << amount << " tick=" << state.tick << "\n";
    return "";
}

std::string do_query(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return "ARGS";
    }
    std::string subcommand = uppercase(tokens[1]);
    std::vector<std::string> lines;
    if (subcommand == "STATE" && tokens.size() == 2) {
        lines = query::query_state(state);
    } else if (subcommand == "LIST" && tokens.size() == 2) {
        lines = query::query_list(state);
    } else if (subcommand == "RANK" && tokens.size() == 2) {
        lines = query::query_rank(state);
    } else if (subcommand == "STATS" && tokens.size() == 2) {
        lines = query::query_stats(state);
    } else if (subcommand == "NEAR" && tokens.size() == 5) {
        int x_value = 0;
        int y_value = 0;
        int radius = 0;
        if (!parser::parse_coord(tokens[2], x_value) || !parser::parse_coord(tokens[3], y_value) ||
            !parser::parse_bounded(tokens[4], 0, 200, radius)) {
            return "SYNTAX";
        }
        lines = query::query_near(state, x_value, y_value, radius);
    } else {
        return "QUERY";
    }
    for (std::size_t index = 0; index < lines.size(); index += 1) {
        std::cout << lines[index] << "\n";
    }
    return "";
}

void execute(GameState &state, bool &initialized, const std::vector<std::string> &tokens) {
    std::string command = uppercase(tokens[0]);
    if (command == "INIT") {
        GameState next;
        std::string code = do_init(tokens, next);
        if (!code.empty()) {
            report_error(code);
            return;
        }
        state = next;
        initialized = true;
        std::cout << "OK INIT tick=0 score=0\n";
        return;
    }
    if (!initialized) {
        report_error("NO_INIT");
        return;
    }
    std::string code;
    if (command == "SPAWN") {
        code = do_spawn(state, tokens);
    } else if (command == "FIRE") {
        code = do_fire(state, tokens);
    } else if (command == "MOVE") {
        code = do_move(state, tokens);
    } else if (command == "SHIELD") {
        code = do_shield(state, tokens);
    } else if (command == "UNDO") {
        code = do_undo(state, tokens);
    } else if (command == "QUERY") {
        code = do_query(state, tokens);
    } else {
        code = "UNKNOWN";
    }
    if (!code.empty()) {
        report_error(code);
    }
}

}

int main() {
    GameState state;
    bool initialized = false;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (uppercase(tokens[0]) == "QUIT") {
            break;
        }
        try {
            execute(state, initialized, tokens);
        } catch (const std::exception &) {
            report_error("INTERNAL");
        }
    }
    return 0;
}
