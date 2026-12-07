#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::ensure_new(const string &ident) const {
    for (const Body &body : bodies_) {
        if (body.ident == ident) fail(Status::DupId, "duplicate identifier");
    }
    if (static_cast<i64>(bodies_.size()) >= MAX_BODIES)
        fail(Status::Capacity, "registry capacity");
}

void Registry::add(const Body &body) {
    ensure_new(body.ident);
    bodies_.push_back(body);
}

const Body &Registry::get(const string &ident) const {
    for (const Body &body : bodies_) {
        if (body.ident == ident) return body;
    }
    fail(Status::NotFound, "body not found");
}

void Registry::replace(const Body &body) {
    for (Body &existing : bodies_) {
        if (existing.ident == body.ident) {
            existing = body;
            return;
        }
    }
    fail(Status::NotFound, "body not found");
}

Body Registry::remove(const string &ident) {
    for (auto it = bodies_.begin(); it != bodies_.end(); ++it) {
        if (it->ident == ident) {
            Body removed = *it;
            bodies_.erase(it);
            return removed;
        }
    }
    fail(Status::NotFound, "body not found");
}

const vector<Body> &Registry::all() const {
    return bodies_;
}

vector<Body> Registry::snapshot() const {
    return bodies_;
}

void Registry::restore(const vector<Body> &bodies) {
    bodies_ = bodies;
}

i64 Registry::count() const {
    return static_cast<i64>(bodies_.size());
}

Totals Registry::aggregate() const {
    Totals totals;
    for (const Body &body : bodies_) {
        totals.mass += body.mass;
        totals.momentum += body.mass * body.v;
        totals.energy += body.energy();
    }
    return totals;
}
