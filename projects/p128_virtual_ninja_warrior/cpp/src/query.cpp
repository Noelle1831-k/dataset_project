#include "app.hpp"

#include <algorithm>

static std::vector<std::string> enemy_detail(GameState &state, int enemy_id) {
    Enemy *enemy = find_enemy(state, enemy_id);
    if (enemy == nullptr) {
        return std::vector<std::string>{"ERR NO_TARGET"};
    }
    std::string line = "ENEMY " + std::to_string(enemy->id) + " hp=" +
                       std::to_string(enemy->hp) + "/" + std::to_string(enemy->max_hp) +
                       " armor=" + std::to_string(enemy->armor) + " threat=" +
                       std::to_string(enemy->threat) + " alive=" + std::to_string(enemy->alive);
    return std::vector<std::string>{line};
}

static std::vector<std::string> top_report(GameState &state, int k) {
    std::vector<Enemy> picked;
    if (!top_k(state, k, picked)) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    std::vector<std::string> lines;
    int place = 1;
    for (size_t index = 0; index < picked.size(); index += 1) {
        lines.push_back("TOP " + std::to_string(place) + " " + std::to_string(picked[index].id) +
                        " " + std::to_string(picked[index].threat));
        place += 1;
    }
    lines.push_back("END TOP " + std::to_string(picked.size()));
    return lines;
}

static std::vector<std::string> range_report(GameState &state, int low, int high) {
    if (low > high) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    std::vector<Enemy> hits;
    std::vector<Enemy> living = alive_enemies(state);
    for (size_t index = 0; index < living.size(); index += 1) {
        if (low <= living[index].threat && living[index].threat <= high) {
            hits.push_back(living[index]);
        }
    }
    std::sort(hits.begin(), hits.end(), [](const Enemy &left, const Enemy &right) {
        return left.id < right.id;
    });
    std::vector<std::string> lines;
    for (size_t index = 0; index < hits.size(); index += 1) {
        lines.push_back("RANGE " + std::to_string(hits[index].id) + " " + std::to_string(hits[index].threat));
    }
    lines.push_back("END RANGE " + std::to_string(hits.size()));
    return lines;
}

std::vector<std::string> query_dispatch(GameState &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    std::string verb = tokens[1];
    if (verb == "TOP") {
        if (tokens.size() != 3) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        int k = 0;
        if (!parse_int(tokens[2], k)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return top_report(state, k);
    }
    if (verb == "RANGE") {
        if (tokens.size() != 4) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        int low = 0;
        int high = 0;
        if (!parse_int(tokens[2], low) || !parse_int(tokens[3], high)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return range_report(state, low, high);
    }
    if (tokens.size() == 2) {
        int enemy_id = 0;
        if (!parse_int(tokens[1], enemy_id)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return enemy_detail(state, enemy_id);
    }
    return std::vector<std::string>{"ERR QUERY"};
}
