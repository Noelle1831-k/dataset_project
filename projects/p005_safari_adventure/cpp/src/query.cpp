#include "app.hpp"

std::string format_animal(const Animal &animal) {
    int tracked = animal.tracked ? 1 : 0;
    return "ANIMAL id=" + animal.id + " species=" + animal.species + " habitat=" + animal.habitat +
        " rarity=" + std::to_string(animal.rarity) + " points=" + std::to_string(animal.points) +
        " tracked=" + std::to_string(tracked) + " dist=" + std::to_string(animal.distance) +
        " photos=" + std::to_string(animal.photos) + " score=" + std::to_string(animal.score);
}

std::string join_lines(const std::vector<std::string> &lines) {
    std::string output;
    for (std::size_t index = 0; index < lines.size(); index += 1) {
        if (index > 0) {
            output += "\n";
        }
        output += lines[index];
    }
    return output;
}

std::string query_state(const Engine &engine) {
    return "STATE terrain=" + engine.terrain + " day=" + std::to_string(engine.day) +
        " water=" + std::to_string(engine.water) + " supplies=" + std::to_string(engine.supplies) +
        " animals=" + std::to_string(animal_count(engine)) + " tracked=" + std::to_string(tracked_count(engine)) +
        " score=" + std::to_string(total_score(engine));
}

std::string query_list(const Engine &engine, const std::string &habitat, const std::string &mode) {
    if (!(valid_terrain(habitat) || habitat == "any")) {
        return "ERR QUERY";
    }
    if (mode != "any" && mode != "tracked" && mode != "untracked") {
        return "ERR QUERY";
    }
    std::vector<Animal> rows;
    for (const Animal &animal : sorted_animals(engine)) {
        if (habitat != "any" && animal.habitat != habitat) {
            continue;
        }
        if (mode == "tracked" && !animal.tracked) {
            continue;
        }
        if (mode == "untracked" && animal.tracked) {
            continue;
        }
        rows.push_back(animal);
    }
    int subtotal = 0;
    for (const Animal &animal : rows) {
        subtotal += animal.score;
    }
    std::vector<std::string> lines;
    lines.push_back("LIST count=" + std::to_string(rows.size()) + " total_score=" + std::to_string(subtotal));
    for (const Animal &animal : rows) {
        lines.push_back(format_animal(animal));
    }
    return join_lines(lines);
}

std::string query_rank(const Engine &engine, int limit) {
    std::vector<Animal> rows = rank_animals(engine, limit);
    std::vector<std::string> lines;
    lines.push_back("RANK count=" + std::to_string(rows.size()));
    for (const Animal &animal : rows) {
        lines.push_back(format_animal(animal));
    }
    return join_lines(lines);
}

std::string cmd_query(Engine &engine, const std::vector<std::string> &tokens) {
    if (!engine.initialized) {
        return "ERR STATE";
    }
    if (tokens.size() == 2 && tokens[1] == "STATE") {
        return query_state(engine);
    }
    if (tokens.size() == 2 && tokens[1] == "STATS") {
        return cmd_stats(engine);
    }
    if (tokens.size() == 4 && tokens[1] == "LIST") {
        return query_list(engine, tokens[2], tokens[3]);
    }
    if (tokens.size() == 3 && tokens[1] == "RANK") {
        int limit = 0;
        if (!parse_int(tokens[2], limit)) {
            return "ERR SYNTAX";
        }
        if (!in_range(limit, 1, 64)) {
            return "ERR RANGE";
        }
        return query_rank(engine, limit);
    }
    return "ERR QUERY";
}
