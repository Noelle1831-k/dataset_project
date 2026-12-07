#include "app.hpp"
#include <algorithm>
#include <set>

App makeApp() {
    App app;
    app.bpm = 120;
    app.swing = 50;
    app.grid = 4;
    app.hits.clear();
    app.history.clear();
    return app;
}

Hit *findHit(App &app, const std::string &id) {
    for (Hit &hit : app.hits) {
        if (hit.id == id) {
            return &hit;
        }
    }
    return nullptr;
}

bool putHit(App &app, const Hit &hit) {
    Hit *existing = findHit(app, hit.id);
    if (existing != nullptr) {
        *existing = hit;
        return true;
    }
    if (static_cast<int>(app.hits.size()) >= MAX_HITS) {
        return false;
    }
    app.hits.push_back(hit);
    return true;
}

bool dropHit(App &app, const std::string &id) {
    for (std::size_t index = 0; index < app.hits.size(); index += 1) {
        if (app.hits[index].id == id) {
            app.hits.erase(app.hits.begin() + static_cast<int>(index));
            return true;
        }
    }
    return false;
}

std::vector<Hit> allHits(const App &app) {
    return app.hits;
}

int distinctSounds(const App &app) {
    std::set<std::string> values;
    for (const Hit &hit : app.hits) {
        values.insert(hit.sound);
    }
    return static_cast<int>(values.size());
}

int distinctSteps(const App &app) {
    std::set<int> values;
    for (const Hit &hit : app.hits) {
        values.insert(hit.step);
    }
    return static_cast<int>(values.size());
}
