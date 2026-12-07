#include "app.hpp"

using namespace std;

void list_cars(const State &state, int min_speed, vector<Car> &out) {
    for (size_t i = 0; i < state.cars.size(); i += 1) {
        if (state.cars[i].speed < min_speed) {
            continue;
        }
        out.push_back(state.cars[i]);
    }
    sort(out.begin(), out.end(), [](const Car &left, const Car &right) {
        return left.id < right.id;
    });
}

void cars_on_track(const State &state, const string &track, vector<string> &out) {
    for (size_t i = 0; i < state.results.size(); i += 1) {
        if (state.results[i].track != track) {
            continue;
        }
        bool seen = false;
        for (size_t j = 0; j < out.size(); j += 1) {
            if (out[j] == state.results[i].car) {
                seen = true;
                break;
            }
        }
        if (seen) {
            continue;
        }
        out.push_back(state.results[i].car);
    }
}

bool fastest_for(const State &state, const string &track, const string &cid,
                 RaceResult &out) {
    bool found = false;
    for (size_t i = 0; i < state.results.size(); i += 1) {
        const RaceResult &res = state.results[i];
        if (res.track != track || res.car != cid) {
            continue;
        }
        if (!found || res.ms < out.ms) {
            out = res;
            found = true;
        }
    }
    return found;
}
