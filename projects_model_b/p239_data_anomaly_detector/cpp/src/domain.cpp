#include "common.hpp"
using namespace std;
using namespace engine;

Entity::Entity() = default;

Entity::Entity(string id, string label, i64 base, i64 limit)
    : ident(std::move(id)), name(std::move(label)), baseline(base), threshold(limit) {}

bool Entity::add_point(i64 value) {
    if (points.size() >= 64) return false;
    points.push_back(value);
    ++revision;
    return true;
}

i64 Entity::deviation(i64 value) const {
    i64 gap = value - baseline;
    return gap < 0 ? -gap : gap;
}

int Entity::anomaly_count() const {
    int total = 0;
    for (i64 value : points) if (deviation(value) > threshold) ++total;
    return total;
}

Entity Entity::clone() const {
    Entity copy(ident, name, baseline, threshold);
    copy.points = points;
    copy.revision = revision;
    return copy;
}

string Entity::status() const {
    return anomaly_count() > 0 ? "FLAGGED" : "CLEAN";
}

Entity engine::make_entity(const string &ident, const string &name, i64 baseline, i64 threshold) {
    if (ident.empty() || name.empty() || threshold < 1 || threshold > 1000000) throw LexError{Status::BadArg};
    if (baseline < -1000000 || baseline > 1000000) throw LexError{Status::BadArg};
    return Entity(ident, name, baseline, threshold);
}
