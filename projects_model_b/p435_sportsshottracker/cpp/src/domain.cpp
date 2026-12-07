#include "common.hpp"

namespace engine {
using namespace std;

const vector<string> &sport_values() {
    static const vector<string> values = {"basketball", "hockey", "soccer"};
    return values;
}

const vector<string> &shot_type_values() {
    static const vector<string> values = {"two", "three", "free", "lateral", "penalty"};
    return values;
}

const vector<string> &outcome_values() {
    static const vector<string> values = {"made", "missed"};
    return values;
}

const vector<string> &zone_values() {
    static const vector<string> values = {"rim", "short", "mid", "long", "deep"};
    return values;
}

i64 zone_index(i64 dist) {
    i64 index = dist / 150;
    if (index < 0) {
        index = 0;
    }
    if (index > 4) {
        index = 4;
    }
    return index;
}

string zone_of(i64 dist) {
    return zone_values()[static_cast<size_t>(zone_index(dist))];
}

bool is_made(const Shot &shot) {
    return shot.outcome == "made";
}

}  // namespace engine
