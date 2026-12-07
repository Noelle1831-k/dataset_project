#include "app.hpp"

#include <cstddef>
#include <sstream>

int average(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

std::string dominant_zone(const State &state) {
    std::string best_zone = "-";
    int best_count = 0;
    for (char zone = 'A'; zone <= 'D'; zone += 1) {
        int count = 0;
        for (std::size_t i = 0; i < state.animals.size(); i += 1) {
            if (state.animals[i].zone[0] == zone) {
                count += 1;
            }
        }
        if (count > best_count) {
            best_count = count;
            best_zone = std::string(1, zone);
        }
    }
    return best_zone;
}

std::string stats(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR ARGS";
    }
    int count = static_cast<int>(state.animals.size());
    int total_health = 0;
    int total_age = 0;
    int total_score = 0;
    int alerts = 0;
    for (std::size_t i = 0; i < state.animals.size(); i += 1) {
        const Animal &animal = state.animals[i];
        total_health += animal.health;
        total_age += animal.age;
        total_score += wellness(animal);
        if (animal.health < 25) {
            alerts += 1;
        }
    }
    std::ostringstream out;
    out << "STATS count=" << count
        << " avg_health=" << average(total_health, count)
        << " avg_age=" << average(total_age, count)
        << " food_left=" << state.food
        << " alerts=" << alerts
        << " released=" << state.released
        << " best_zone=" << dominant_zone(state)
        << " wellness=" << total_score;
    return out.str();
}
