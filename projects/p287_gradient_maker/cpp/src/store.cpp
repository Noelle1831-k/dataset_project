#include "app.hpp"

using namespace std;

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    return c - 'A' + 10;
}

void rgb_of(const string &hx, int &r, int &g, int &b) {
    r = hex_digit(hx[0]) * 16 + hex_digit(hx[1]);
    g = hex_digit(hx[2]) * 16 + hex_digit(hx[3]);
    b = hex_digit(hx[4]) * 16 + hex_digit(hx[5]);
}

int lum_of(int r, int g, int b) {
    return (299 * r + 587 * g + 114 * b) / 1000;
}

Gradient *find_gradient(Store &store, const string &gid) {
    for (size_t i = 0; i < store.items.size(); i += 1) {
        if (store.items[i].gid == gid) {
            return &store.items[i];
        }
    }
    return nullptr;
}

const Gradient *find_gradient(const Store &store, const string &gid) {
    for (size_t i = 0; i < store.items.size(); i += 1) {
        if (store.items[i].gid == gid) {
            return &store.items[i];
        }
    }
    return nullptr;
}

bool store_has(const Store &store, const string &gid) {
    return find_gradient(store, gid) != nullptr;
}

Gradient *create_gradient(Store &store, const string &gid, const string &gtype, int angle, int opacity) {
    Gradient g;
    g.gid = gid;
    g.gtype = gtype;
    g.angle = angle;
    g.opacity = opacity;
    store.items.push_back(g);
    return &store.items.back();
}

bool remove_gradient(Store &store, const string &gid) {
    for (size_t i = 0; i < store.items.size(); i += 1) {
        if (store.items[i].gid == gid) {
            store.items.erase(store.items.begin() + (long)i);
            return true;
        }
    }
    return false;
}

vector<string> sorted_ids(const Store &store) {
    vector<string> ids;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        ids.push_back(store.items[i].gid);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

vector<Gradient> snapshot_store(const Store &store) {
    return store.items;
}

void restore_store(Store &store, const vector<Gradient> &snap) {
    store.items = snap;
}

int stop_index(const Gradient &g, int pos) {
    for (size_t i = 0; i < g.stops.size(); i += 1) {
        if (g.stops[i].pos == pos) {
            return (int)i;
        }
    }
    return -1;
}

bool put_stop(Gradient &g, int pos, const string &hx) {
    int r = 0;
    int gval = 0;
    int b = 0;
    rgb_of(hx, r, gval, b);
    int idx = stop_index(g, pos);
    if (idx >= 0) {
        g.stops[(size_t)idx].r = r;
        g.stops[(size_t)idx].g = gval;
        g.stops[(size_t)idx].b = b;
        return false;
    }
    Stop st;
    st.pos = pos;
    st.r = r;
    st.g = gval;
    st.b = b;
    g.stops.push_back(st);
    return true;
}

int stop_count(const Gradient &g) {
    return (int)g.stops.size();
}

int span_width(const Gradient &g) {
    if (g.stops.size() < 2) {
        return 0;
    }
    int low = g.stops[0].pos;
    int high = low;
    for (size_t i = 1; i < g.stops.size(); i += 1) {
        if (g.stops[i].pos < low) {
            low = g.stops[i].pos;
        }
        if (g.stops[i].pos > high) {
            high = g.stops[i].pos;
        }
    }
    return high - low;
}

int mean_lum(const Gradient &g) {
    if (g.stops.empty()) {
        return 0;
    }
    int total = 0;
    for (size_t i = 0; i < g.stops.size(); i += 1) {
        const Stop &s = g.stops[i];
        total += lum_of(s.r, s.g, s.b);
    }
    return total / (int)g.stops.size();
}

vector<Stop> sorted_stops(const Gradient &g) {
    vector<Stop> copy = g.stops;
    sort(copy.begin(), copy.end(), [](const Stop &a, const Stop &b) {
        return a.pos < b.pos;
    });
    return copy;
}
