#include "app.hpp"

using namespace std;

State::State() : canvas_w(0), canvas_h(0) {}

bool State::has_canvas() const {
    return canvas_w > 0 && canvas_h > 0;
}

long long State::area() const {
    return static_cast<long long>(canvas_w) * static_cast<long long>(canvas_h);
}

State State::clone() const {
    return *this;
}

void State::restore(const State &snap) {
    canvas_w = snap.canvas_w;
    canvas_h = snap.canvas_h;
    images = snap.images;
    frames = snap.frames;
    places = snap.places;
}

int area_of(const Placement &place) {
    return place.w * place.h;
}

int matte_of(const Placement &place, int border) {
    int inner_w = place.w - 2 * border;
    int inner_h = place.h - 2 * border;
    if (inner_w < 0) {
        inner_w = 0;
    }
    if (inner_h < 0) {
        inner_h = 0;
    }
    return place.w * place.h - inner_w * inner_h;
}

int border_of(const State &state, int fid) {
    map<int, Frame>::const_iterator it = state.frames.find(fid);
    if (it == state.frames.end()) {
        return 0;
    }
    return it->second.border;
}
