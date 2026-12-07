#include "common.hpp"

#include <string>
#include <vector>

using namespace std;

namespace engine {

i64 scoreOf(const Car &car, const Session &session) {
    i64 total = car.dist / 5;
    total += car.bonus * 20;
    if (car.status == kStatusFinished) {
        total += (session.limit - car.ticks) * 2;
    }
    total -= car.wear * 3;
    return total;
}

i64 medianInt(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) / 2;
    return ordered[index];
}

i64 percentileInt(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    if (percent <= 0) {
        return ordered.front();
    }
    if (percent >= 100) {
        return ordered.back();
    }
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(percent)) / 100;
    return ordered[index];
}

string carLine(const Car &car) {
    return "CAR id=" + car.cid + " name=" + car.name + " dist=" + to_string(car.dist) +
           " ticks=" + to_string(car.ticks) + " fuel=" + to_string(car.fuel) +
           " wear=" + to_string(car.wear) + " bonus=" + to_string(car.bonus) +
           " moves=" + to_string(car.moves) + " status=" + car.status;
}

string rowLine(i64 position, const Car &car, i64 score) {
    return "ROW pos=" + to_string(position) + " id=" + car.cid +
           " score=" + to_string(score) + " dist=" + to_string(car.dist) +
           " ticks=" + to_string(car.ticks) + " status=" + car.status;
}

vector<string> snapshotLines(const Registry &registry) {
    const Session &session = registry.session();
    vector<Car> cars = registry.sortedCars();
    vector<i64> tick_values;
    for (const Car &car : cars) {
        tick_values.push_back(car.ticks);
    }
    string header = "STATE track=" + session.track + " laps=" + to_string(session.laps) +
                    " limit=" + to_string(session.limit) + " cars=" +
                    to_string(registry.count()) + " moves=" + to_string(session.moves) +
                    " undo=" + to_string(session.undos) + " finished=" +
                    to_string(registry.countStatus(kStatusFinished)) +
                    " median_ticks=" + to_string(medianInt(tick_values)) +
                    " p90_ticks=" + to_string(percentileInt(tick_values, 90));
    vector<string> lines;
    lines.push_back(header);
    for (const Car &car : cars) {
        lines.push_back(carLine(car));
    }
    return lines;
}

}  // namespace engine
