#include "app.hpp"

using namespace std;

// Filtering, listing and predicate matching over car records.

string car_line(const Car &car) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer),
             "CAR %d %s grip=%d power=%d damage=%d best=%lld runs=%d",
             car.cid, car.name.c_str(), car.grip, car.power, car.damage,
             car.best, car.runs);
    return string(buffer);
}

vector<string> listing(const World &w, int limit) {
    vector<const Car *> picks = ranked_cars(w);
    int cap = limit;
    if (cap > static_cast<int>(picks.size())) {
        cap = static_cast<int>(picks.size());
    }
    vector<string> lines;
    int pos = 0;
    for (size_t i = 0; i < picks.size(); i += 1) {
        pos += 1;
        if (pos > cap) {
            break;
        }
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "RANK %d %d %s %lld", pos,
                 picks[i]->cid, picks[i]->name.c_str(), picks[i]->best);
        lines.push_back(string(buffer));
    }
    return lines;
}

vector<string> matching(const World &w, long long min_best) {
    vector<string> lines;
    vector<int> ids = w.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Car *car = w.find(ids[i]);
        if (car == NULL) {
            continue;
        }
        if (car->best < min_best) {
            continue;
        }
        if (car->damage > 50) {
            continue;
        }
        lines.push_back(car_line(*car));
    }
    return lines;
}

bool lookup_line(const World &w, int cid, string &out) {
    const Car *car = w.find(cid);
    if (car == NULL) {
        return false;
    }
    out = car_line(*car);
    return true;
}
