#include "app.hpp"

int countStatus(const std::vector<Car *> &cars, const std::string &status) {
    int total = 0;
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i]->status == status) {
            total += 1;
        }
    }
    return total;
}

int sumPositions(const std::vector<Car *> &cars) {
    int total = 0;
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        total += cars[i]->pos;
    }
    return total;
}

int fastestFinish(const std::vector<Car *> &cars) {
    int best = -1;
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i]->status != "FINISHED") {
            continue;
        }
        if (best < 0 || cars[i]->ticks < best) {
            best = cars[i]->ticks;
        }
    }
    return best;
}

std::string cmdStats(World &world, const std::vector<std::string> &args) {
    needArgs(args, 0);
    Race &race = requireRace(world);
    std::vector<Car *> cars = allCars(race);
    int total = static_cast<int>(cars.size());
    int running = countStatus(cars, "RUNNING");
    int finished = countStatus(cars, "FINISHED");
    int crashed = countStatus(cars, "CRASHED");
    int posSum = sumPositions(cars);
    Car *top = leader(cars);
    std::string lead = top == nullptr ? "-" : top->id;
    int avg = total > 0 ? posSum / total : 0;
    int best = fastestFinish(cars);
    std::string bestText = best < 0 ? "-" : std::to_string(best);
    std::string out = "STATS cars=" + std::to_string(total);
    out += " running=" + std::to_string(running);
    out += " finished=" + std::to_string(finished);
    out += " crashed=" + std::to_string(crashed);
    out += " total_pos=" + std::to_string(posSum);
    out += " lead=" + lead;
    out += " avg_pos=" + std::to_string(avg);
    out += " best_ticks=" + bestText;
    return out;
}
