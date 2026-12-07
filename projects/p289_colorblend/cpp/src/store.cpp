#include "app.hpp"

#include <algorithm>

Stop::Stop() : sid(""), pos(0), r(0), g(0), b(0), a(0) {
}

Stop::Stop(const std::string &sid_value, int pos_value, int red, int green,
           int blue, int alpha)
    : sid(sid_value), pos(pos_value), r(red), g(green), b(blue), a(alpha) {
}

Stop Stop::copy() const {
    return Stop(sid, pos, r, g, b, a);
}

int Stop::field(const std::string &name) const {
    if (name == "p") {
        return pos;
    }
    if (name == "r") {
        return r;
    }
    if (name == "g") {
        return g;
    }
    if (name == "b") {
        return b;
    }
    return a;
}

void Stop::set_field(const std::string &name, int value) {
    if (name == "p") {
        pos = value;
    } else if (name == "r") {
        r = value;
    } else if (name == "g") {
        g = value;
    } else if (name == "b") {
        b = value;
    } else {
        a = value;
    }
}

Store::Store() {
}

std::vector<Stop> Store::snapshot() const {
    std::vector<Stop> copy;
    for (std::size_t index = 0; index < items.size(); ++index) {
        copy.push_back(items[index].copy());
    }
    return copy;
}

void Store::restore(const std::vector<Stop> &snap) {
    items.clear();
    for (std::size_t index = 0; index < snap.size(); ++index) {
        items.push_back(snap[index].copy());
    }
}

int Store::find(const std::string &sid) const {
    for (std::size_t index = 0; index < items.size(); ++index) {
        if (items[index].sid == sid) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool Store::add(const Stop &stop) {
    if (items.size() >= 256 || find(stop.sid) >= 0) {
        return false;
    }
    items.push_back(stop.copy());
    return true;
}

bool Store::remove(const std::string &sid) {
    int index = find(sid);
    if (index < 0) {
        return false;
    }
    items.erase(items.begin() + index);
    return true;
}

std::vector<Stop> Store::ordered() const {
    std::vector<Stop> result = snapshot();
    std::sort(result.begin(), result.end(), [](const Stop &left, const Stop &right) {
        if (left.pos != right.pos) {
            return left.pos < right.pos;
        }
        return left.sid < right.sid;
    });
    return result;
}
