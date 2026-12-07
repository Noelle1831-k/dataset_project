#include "app.hpp"

using namespace std;

string cmd_stats(const State &state, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR E_ARGS";
    }
    if (!state.has_canvas()) {
        return "ERR E_NO_CANVAS";
    }
    int count = static_cast<int>(state.places.size());
    long long total = 0;
    long long matte = 0;
    int top = 0;
    int low = 0;
    bool first = true;
    map<int, Placement>::const_iterator it = state.places.begin();
    while (it != state.places.end()) {
        const Placement &place = it->second;
        int area = area_of(place);
        total += static_cast<long long>(area);
        matte += static_cast<long long>(matte_of(place, border_of(state, place.fid)));
        if (first) {
            top = area;
            low = area;
            first = false;
        } else if (area > top) {
            top = area;
        } else if (area < low) {
            low = area;
        }
        ++it;
    }
    long long canvas = state.area();
    long long free_area = canvas - total;
    if (free_area < 0) {
        free_area = 0;
    }
    long long mean = count > 0 ? total / count : 0;
    return "STATS " + to_string(count) + " " +
           to_string(static_cast<int>(state.images.size())) + " " +
           to_string(static_cast<int>(state.frames.size())) + " " +
           to_string(canvas) + " " + to_string(total) + " " +
           to_string(free_area) + " " + to_string(mean) + " " +
           to_string(top) + " " + to_string(low) + " " + to_string(matte);
}
