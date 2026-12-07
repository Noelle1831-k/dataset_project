#include "common.hpp"

using namespace std;
using namespace engine;

Status Registry::add(const Route &route) {
    if (routes_.count(route.id) != 0) {
        return Status::Duplicate;
    }
    routes_[route.id] = route;
    return Status::Ok;
}

const Route *Registry::find(const string &id) const {
    auto found = routes_.find(id);
    return found == routes_.end() ? nullptr : &found->second;
}

Route *Registry::find_mut(const string &id) {
    auto found = routes_.find(id);
    return found == routes_.end() ? nullptr : &found->second;
}

Status Registry::replace_existing(const Route &route) {
    auto found = routes_.find(route.id);
    if (found == routes_.end()) {
        return Status::NotFound;
    }
    found->second = route;
    return Status::Ok;
}

Status Registry::remove(const string &id) {
    auto found = routes_.find(id);
    if (found == routes_.end()) {
        return Status::NotFound;
    }
    routes_.erase(found);
    return Status::Ok;
}

void Registry::replace_all(const map<string, Route> &routes) {
    routes_ = routes;
}

const map<string, Route> &Registry::routes() const {
    return routes_;
}

size_t Registry::count() const {
    return routes_.size();
}

vector<string> Registry::places() const {
    set<string> found;
    for (const auto &item : routes_) {
        found.insert(item.second.src);
        found.insert(item.second.dst);
    }
    return vector<string>(found.begin(), found.end());
}
