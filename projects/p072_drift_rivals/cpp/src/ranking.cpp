#include "app.hpp"

using namespace std;

// Deterministic multi-key ranking with explicit tie-breaking.

static bool car_less(const Car *a, const Car *b) {
    if (a->best != b->best) {
        return a->best > b->best;
    }
    if (a->damage != b->damage) {
        return a->damage < b->damage;
    }
    return a->cid < b->cid;
}

vector<const Car *> ranked_cars(const World &w) {
    vector<const Car *> picks;
    vector<int> ids = w.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Car *car = w.find(ids[i]);
        if (car != NULL) {
            picks.push_back(car);
        }
    }
    if (picks.size() <= 1) {
        return picks;
    }
    std::sort(picks.begin(), picks.end(), car_less);
    return picks;
}

const Car *leader(const World &w) {
    vector<const Car *> picks = ranked_cars(w);
    if (picks.size() == 0) {
        return NULL;
    }
    return picks[0];
}

vector<const Car *> top_best(const World &w, int limit) {
    vector<const Car *> picks = ranked_cars(w);
    if (limit <= 0) {
        return vector<const Car *>();
    }
    if (limit < static_cast<int>(picks.size())) {
        picks.resize(static_cast<size_t>(limit));
    }
    return picks;
}
