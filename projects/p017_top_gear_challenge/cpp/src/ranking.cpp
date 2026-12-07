#include "app.hpp"
#include <algorithm>

bool compare_cars(const Car &a, const Car &b) {
    if (a.finished != b.finished) {
        return a.finished > b.finished;
    }
    if (a.finished) {
        if (a.elapsed != b.elapsed) {
            return a.elapsed < b.elapsed;
        }
        if (a.points != b.points) {
            return a.points > b.points;
        }
    } else {
        if (a.pos != b.pos) {
            return a.pos > b.pos;
        }
        if (a.points != b.points) {
            return a.points > b.points;
        }
    }
    return a.cid < b.cid;
}

std::string cmd_rank(State &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    std::vector<Car> ordered = state.cars;
    std::sort(ordered.begin(), ordered.end(), compare_cars);
    std::string output = "RANK " + std::to_string(ordered.size());
    for (std::size_t index = 0; index < ordered.size(); index += 1) {
        const Car &car = ordered[index];
        std::string status = car.finished ? "FIN" : "RUN";
        output += "\n" + std::to_string(index + 1) + " " + car.cid + " " + status +
                  " " + std::to_string(car.pos) + " " + std::to_string(car.points) +
                  " " + std::to_string(car.elapsed);
    }
    return output;
}
