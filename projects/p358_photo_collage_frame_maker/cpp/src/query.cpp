#include "app.hpp"

using namespace std;

bool place_less(const Placement &a, const Placement &b) {
    if (a.y != b.y) {
        return a.y < b.y;
    }
    if (a.x != b.x) {
        return a.x < b.x;
    }
    return a.pid < b.pid;
}

string format_place(const State &state, const Placement &place) {
    int border = border_of(state, place.fid);
    int area = area_of(place);
    int matte = matte_of(place, border);
    return "P " + to_string(place.pid) + " " + to_string(place.iid) + " " +
           to_string(place.fid) + " " + to_string(place.x) + " " +
           to_string(place.y) + " " + to_string(place.w) + " " +
           to_string(place.h) + " " + to_string(area) + " " + to_string(matte);
}

string cmd_list(const State &state, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR E_ARGS";
    }
    if (!state.has_canvas()) {
        return "ERR E_NO_CANVAS";
    }
    vector<Placement> ordered;
    map<int, Placement>::const_iterator it = state.places.begin();
    while (it != state.places.end()) {
        ordered.push_back(it->second);
        ++it;
    }
    sort(ordered.begin(), ordered.end(), place_less);
    string out = "LIST " + to_string(ordered.size());
    size_t index = 0;
    while (index < ordered.size()) {
        out += "\n" + format_place(state, ordered[index]);
        index += 1;
    }
    return out;
}
