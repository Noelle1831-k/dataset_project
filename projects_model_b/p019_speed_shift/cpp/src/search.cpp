#include "common.hpp"

using namespace std;
using namespace engine;

static bool carBefore(const Car &a, const Car &b) {
    if (a.top != b.top) {
        return a.top > b.top;
    }
    if (a.grip != b.grip) {
        return a.grip > b.grip;
    }
    return a.id < b.id;
}

static bool rowBefore(const Entrant &a, const Entrant &b) {
    if (a.dist != b.dist) {
        return a.dist > b.dist;
    }
    if (a.speed != b.speed) {
        return a.speed > b.speed;
    }
    return a.id < b.id;
}

vector<Car> engine::filterCars(const vector<Car> &cars, i64 minTop, i64 minGrip) {
    vector<Car> kept;
    for (const Car &car : cars) {
        if (car.top < minTop || car.grip < minGrip) {
            continue;
        }
        kept.push_back(car);
    }
    sort(kept.begin(), kept.end(), carBefore);
    return kept;
}

vector<string> engine::renderFilter(const vector<Car> &cars, i64 minTop, i64 minGrip) {
    vector<Car> kept = filterCars(cars, minTop, minGrip);
    vector<string> lines;
    lines.push_back("CARS " + to_string(kept.size()));
    for (const Car &car : kept) {
        lines.push_back("CAR " + car.id + " " + to_string(car.top) + " " + to_string(car.accel) +
                        " " + to_string(car.grip));
    }
    return lines;
}

vector<Entrant> engine::standings(const Race &race) {
    vector<Entrant> rows;
    rows.reserve(race.entrants.size());
    for (const auto &pair : race.entrants) {
        rows.push_back(pair.second);
    }
    sort(rows.begin(), rows.end(), rowBefore);
    return rows;
}

vector<string> engine::renderBoard(const Race *race, i64 limit) {
    if (race == nullptr) {
        return errLine(ErrCode::NotFound);
    }
    vector<Entrant> rows = standings(*race);
    i64 cap = static_cast<i64>(rows.size());
    if (limit >= 0 && limit < cap) {
        cap = limit;
    }
    vector<string> lines;
    lines.push_back("BOARD " + race->id + " " + to_string(cap));
    for (i64 index = 0; index < cap; ++index) {
        const Entrant &row = rows[static_cast<size_t>(index)];
        string flag = row.finished ? "FIN" : "RUN";
        lines.push_back("P" + to_string(index + 1) + " " + row.id + " " + to_string(row.dist) + " " +
                        to_string(row.speed) + " " + to_string(row.gear) + " " + to_string(row.laps) +
                        " " + flag);
    }
    return lines;
}
