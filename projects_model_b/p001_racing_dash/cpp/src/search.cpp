#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool compare_total(const Car *left, const Car *right)
{
    int left_finished = left->status == CarStatus::Finished ? 0 : 1;
    int right_finished = right->status == CarStatus::Finished ? 0 : 1;
    if (left_finished != right_finished) {
        return left_finished < right_finished;
    }
    if (left_finished == 0) {
        if (left->finish_tick != right->finish_tick) {
            return left->finish_tick < right->finish_tick;
        }
        if (left->finish_seq != right->finish_seq) {
            return left->finish_seq < right->finish_seq;
        }
    }
    if (left->dist != right->dist) {
        return left->dist > right->dist;
    }
    return left->car_id < right->car_id;
}

int compare_ids(const Car *left, const Car *right)
{
    return left->car_id < right->car_id ? -1 : left->car_id > right->car_id;
}

}

i64 engine::srch_laps_of(const Car &car)
{
    return car.dist / TRACK_LEN;
}

vector<Car *> engine::srch_filter_cars(const vector<Car *> &cars,
                                       const string &status_filter,
                                       i64 min_energy)
{
    vector<Car *> chosen;
    for (Car *car : cars) {
        if (!status_filter.empty() &&
            dom_status_name(car->status) != status_filter) {
            continue;
        }
        if (car->energy < min_energy) {
            continue;
        }
        chosen.push_back(car);
    }
    return chosen;
}

vector<Car *> engine::srch_sort_cars(vector<Car *> cars, const string &mode)
{
    if (mode == "energy") {
        sort(cars.begin(), cars.end(), [](const Car *left, const Car *right) {
            if (left->energy != right->energy) {
                return left->energy > right->energy;
            }
            if (left->dist != right->dist) {
                return left->dist > right->dist;
            }
            return compare_ids(left, right) < 0;
        });
    } else if (mode == "laps") {
        sort(cars.begin(), cars.end(), [](const Car *left, const Car *right) {
            i64 left_laps = srch_laps_of(*left);
            i64 right_laps = srch_laps_of(*right);
            if (left_laps != right_laps) {
                return left_laps > right_laps;
            }
            if (left->dist != right->dist) {
                return left->dist > right->dist;
            }
            return compare_ids(left, right) < 0;
        });
    } else if (mode == "name") {
        sort(cars.begin(), cars.end(), [](const Car *left, const Car *right) {
            if (left->name != right->name) {
                return left->name < right->name;
            }
            return compare_ids(left, right) < 0;
        });
    } else {
        sort(cars.begin(), cars.end(), compare_total);
    }
    return cars;
}

vector<Car *> engine::srch_leaderboard(const vector<Car *> &cars,
                                       const string &status_filter,
                                       i64 min_energy, const string &mode,
                                       size_t top_k)
{
    vector<Car *> ranked = srch_sort_cars(
        srch_filter_cars(cars, status_filter, min_energy), mode);
    if (ranked.size() > top_k) {
        ranked.resize(top_k);
    }
    return ranked;
}
