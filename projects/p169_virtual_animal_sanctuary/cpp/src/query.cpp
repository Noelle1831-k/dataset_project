#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <sstream>

bool matches_zone(const Animal &animal, const std::string &zone) {
    if (zone == "*") {
        return true;
    }
    return animal.zone == zone;
}

std::vector<Animal> collect(const State &state, const std::string &zone) {
    std::vector<Animal> selected;
    for (std::size_t i = 0; i < state.animals.size(); i += 1) {
        if (matches_zone(state.animals[i], zone)) {
            selected.push_back(state.animals[i]);
        }
    }
    std::sort(selected.begin(), selected.end(),
              [](const Animal &left, const Animal &right) {
                  return left.id < right.id;
              });
    return selected;
}

std::string list_animals(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &zone = tokens[1];
    std::string scratch;
    if (zone != "*" && !parse_zone(zone, scratch)) {
        return "ERR ZONE";
    }
    std::vector<Animal> selected = collect(state, zone);
    std::ostringstream out;
    out << "LIST " << selected.size();
    for (std::size_t i = 0; i < selected.size(); i += 1) {
        const Animal &animal = selected[i];
        out << "\n" << animal.id << " " << animal.species << " " << animal.age
            << " " << animal.health << " " << animal.zone << " "
            << wellness(animal);
    }
    return out.str();
}

int zone_count(const State &state, const std::string &zone) {
    int total = 0;
    for (std::size_t i = 0; i < state.animals.size(); i += 1) {
        if (state.animals[i].zone == zone) {
            total += 1;
        }
    }
    return total;
}

int healthy_count(const State &state, int threshold) {
    int total = 0;
    for (std::size_t i = 0; i < state.animals.size(); i += 1) {
        if (state.animals[i].health >= threshold) {
            total += 1;
        }
    }
    return total;
}

int population(const State &state) {
    return static_cast<int>(state.animals.size());
}
