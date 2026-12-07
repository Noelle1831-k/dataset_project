#include "common.hpp"

namespace engine {

using namespace std;

vector<string> filter_cars(const Repository &repository, const map<string, string> &args) {
    require_keys(args, {}, {"min_points", "min_races", "status"});
    i64 min_points = args.count("min_points") != 0
        ? int_in(args.at("min_points"), 0, 100000) : 0;
    i64 min_races = args.count("min_races") != 0
        ? int_in(args.at("min_races"), 0, 100000) : 0;
    string status = args.count("status") != 0 ? args.at("status") : "all";
    if (status != "all" && status != "ready" && status != "retired") {
        throw Fault("ARG");
    }
    vector<Car> selected;
    for (const Car &car : repository.cars()) {
        if (car.points < min_points || car.races < min_races) {
            continue;
        }
        if (status == "ready" && car.damage >= DAMAGE_LIMIT) {
            continue;
        }
        if (status == "retired" && car.damage < DAMAGE_LIMIT) {
            continue;
        }
        selected.push_back(car);
    }
    vector<string> lines = {"OK FILTER count=" + to_string(selected.size())};
    for (const Car &car : selected) {
        lines.push_back("CAR car=" + car.car_id + " points=" + to_string(car.points)
            + " best=" + to_string(car.best) + " races=" + to_string(car.races)
            + " damage=" + to_string(car.damage) + " tune=" + to_string(car.tune));
    }
    return lines;
}

vector<Car> order_cars(vector<Car> cars, const string &sort_key) {
    sort(cars.begin(), cars.end(), [&sort_key](const Car &left, const Car &right) {
        i64 primary_left = left.points;
        i64 primary_right = right.points;
        if (sort_key == "best") {
            primary_left = left.best;
            primary_right = right.best;
        } else if (sort_key == "races") {
            primary_left = left.races;
            primary_right = right.races;
        }
        if (primary_left != primary_right) {
            return primary_left > primary_right;
        }
        return left.car_id < right.car_id;
    });
    return cars;
}

vector<string> leaderboard(const Repository &repository, int top_k,
                           const string &sort_key) {
    vector<Car> cars = order_cars(repository.cars(), sort_key);
    if (cars.empty()) {
        throw Fault("EMPTY");
    }
    size_t shown = min(static_cast<size_t>(top_k), cars.size());
    vector<string> lines = {"OK LEADERBOARD count=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Car &car = cars[index];
        lines.push_back("RANK pos=" + to_string(index + 1) + " car=" + car.car_id
            + " points=" + to_string(car.points) + " best=" + to_string(car.best)
            + " races=" + to_string(car.races));
    }
    return lines;
}

} // namespace engine
