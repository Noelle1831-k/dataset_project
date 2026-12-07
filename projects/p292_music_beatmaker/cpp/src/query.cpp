#include "app.hpp"
#include <algorithm>

bool matchesSound(const Hit &hit, const std::string &sound) {
    return sound == "*" || hit.sound == sound;
}

bool inRange(const Hit &hit, int low, int high) {
    return hit.step >= low && hit.step <= high;
}

std::vector<Hit> filterHits(const App &app, const std::string &sound) {
    std::vector<Hit> filtered;
    for (const Hit &hit : app.hits) {
        if (matchesSound(hit, sound)) {
            filtered.push_back(hit);
        }
    }
    return filtered;
}

bool hitBefore(const Hit &left, const Hit &right) {
    if (left.step != right.step) {
        return left.step < right.step;
    }
    if (left.vel != right.vel) {
        return left.vel > right.vel;
    }
    return left.id < right.id;
}

std::vector<Hit> queryHits(const App &app, const std::string &sound,
                           int low, int high) {
    std::vector<Hit> selected;
    for (const Hit &hit : filterHits(app, sound)) {
        if (inRange(hit, low, high)) {
            selected.push_back(hit);
        }
    }
    std::sort(selected.begin(), selected.end(), hitBefore);
    return selected;
}

int countSteps(const App &app, const std::string &sound, int low, int high) {
    int count = 0;
    for (const Hit &hit : filterHits(app, sound)) {
        if (inRange(hit, low, high)) {
            count += 1;
        }
    }
    return count;
}
