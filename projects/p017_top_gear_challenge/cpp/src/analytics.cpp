#include "app.hpp"
#include <algorithm>

std::string cmd_stats(State &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    int count = static_cast<int>(state.cars.size());
    int finished = 0;
    int total_points = 0;
    int total_distance = 0;
    for (std::size_t index = 0; index < state.cars.size(); index += 1) {
        const Car &car = state.cars[index];
        finished += car.finished;
        total_points += car.points;
        total_distance += car.pos;
    }
    int average = count > 0 ? total_points / count : 0;
    std::vector<int> values;
    for (std::size_t index = 0; index < state.cars.size(); index += 1) {
        values.push_back(state.cars[index].points);
    }
    std::sort(values.begin(), values.end());
    int median = 0;
    if (count > 0 && count % 2 == 1) {
        median = values[static_cast<std::size_t>(count / 2)];
    } else if (count > 0) {
        int middle = count / 2;
        median = (values[static_cast<std::size_t>(middle - 1)] +
                  values[static_cast<std::size_t>(middle)]) / 2;
    }
    std::string best_id = "-";
    int best_points = 0;
    for (std::size_t index = 0; index < state.cars.size(); index += 1) {
        const Car &car = state.cars[index];
        if (best_id == "-" || car.points > best_points) {
            best_id = car.cid;
            best_points = car.points;
        } else if (car.points == best_points && car.cid < best_id) {
            best_id = car.cid;
        }
    }
    return "STATS " + std::to_string(count) + " " + std::to_string(finished) + " " +
           std::to_string(state.retired) + " " + std::to_string(total_points) + " " +
           std::to_string(total_distance) + " " + std::to_string(average) + " " +
           std::to_string(median) + " " + best_id + " " + std::to_string(best_points);
}
