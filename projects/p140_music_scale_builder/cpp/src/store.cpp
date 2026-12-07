#include "app.hpp"

using namespace std;

static bool id_less(const Scale &left, const Scale &right) {
    return left.id < right.id;
}

Scale *find_scale(State &state, const string &id) {
    for (size_t index = 0; index < state.scales.size(); index += 1) {
        if (state.scales[index].id == id) {
            return &state.scales[index];
        }
    }
    return NULL;
}

void insert_scale(State &state, const Scale &scale) {
    state.scales.push_back(scale);
    sort(state.scales.begin(), state.scales.end(), id_less);
}

int scale_span(const Scale &scale) {
    if (scale.degrees.empty()) {
        return 0;
    }
    return 12 * (scale.hi - scale.lo) + scale.degrees.back() - scale.degrees.front();
}

void sort_degrees(Scale &scale) {
    sort(scale.degrees.begin(), scale.degrees.end());
}
