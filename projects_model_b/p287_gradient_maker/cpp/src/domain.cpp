#include "common.hpp"

#include <cstdio>

using namespace std;

namespace engine {

Gradient::Gradient() : angle(0), opacity(100) {}

Gradient::Gradient(string gid, string gtype, i64 degrees)
    : id(std::move(gid)), type(std::move(gtype)), angle(degrees), opacity(100) {}

Stop *Gradient::find(i64 pos) {
    for (size_t index = 0; index < stops.size(); ++index) {
        if (stops[index].pos == pos) {
            return &stops[index];
        }
    }
    return nullptr;
}

const Stop *Gradient::find(i64 pos) const {
    for (size_t index = 0; index < stops.size(); ++index) {
        if (stops[index].pos == pos) {
            return &stops[index];
        }
    }
    return nullptr;
}

bool Gradient::putStop(const Stop &stop) {
    Stop *existing = find(stop.pos);
    if (existing != nullptr) {
        existing->r = stop.r;
        existing->g = stop.g;
        existing->b = stop.b;
        existing->alpha = stop.alpha;
        return false;
    }
    stops.push_back(stop);
    sort(stops.begin(), stops.end(), [](const Stop &left, const Stop &right) {
        return left.pos < right.pos;
    });
    return true;
}

bool Gradient::dropStop(i64 pos) {
    for (size_t index = 0; index < stops.size(); ++index) {
        if (stops[index].pos == pos) {
            stops.erase(stops.begin() + static_cast<vector<Stop>::difference_type>(index));
            return true;
        }
    }
    return false;
}

string Gradient::describe() const {
    char buffer[160];
    snprintf(buffer, sizeof(buffer), "id=%s type=%s angle=%lld stops=%lld opacity=%lld",
             id.c_str(), type.c_str(), static_cast<long long>(angle),
             static_cast<long long>(stops.size()), static_cast<long long>(opacity));
    return string(buffer);
}

string formatColor(const i64 rgb[3]) {
    char buffer[8];
    snprintf(buffer, sizeof(buffer), "%02llX%02llX%02llX",
             static_cast<unsigned long long>(rgb[0]),
             static_cast<unsigned long long>(rgb[1]),
             static_cast<unsigned long long>(rgb[2]));
    return string(buffer);
}

}  // namespace engine
