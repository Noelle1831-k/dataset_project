#include "common.hpp"
using namespace std;
using namespace engine;

size_t Registry::size() const {
    return items_.size();
}

bool Registry::contains(const string &wid) const {
    return items_.count(wid) != 0;
}

Workspace Registry::get(const string &wid) const {
    auto found = items_.find(wid);
    if (found == items_.end()) {
        throw ProtocolError("NOT_FOUND");
    }
    return found->second;
}

Workspace Registry::add(const Workspace &workspace) {
    if (items_.count(workspace.wid) != 0) {
        throw ProtocolError("DUPLICATE");
    }
    items_[workspace.wid] = workspace;
    return workspace;
}

Workspace Registry::replace(const Workspace &workspace) {
    if (items_.count(workspace.wid) == 0) {
        throw ProtocolError("NOT_FOUND");
    }
    items_[workspace.wid] = workspace;
    return workspace;
}

Workspace Registry::remove(const string &wid) {
    Workspace workspace = get(wid);
    items_.erase(wid);
    return workspace;
}

vector<Workspace> Registry::ordered() const {
    vector<Workspace> output;
    output.reserve(items_.size());
    for (const auto &entry : items_) {
        output.push_back(entry.second);
    }
    sort(output.begin(), output.end(), [](const Workspace &left, const Workspace &right) {
        return left.wid < right.wid;
    });
    return output;
}

Totals Registry::totals() const {
    i64 seats = 0;
    i64 occupied = 0;
    for (const auto &entry : items_) {
        seats += entry.second.seats;
        occupied += entry.second.occupied;
    }
    return Totals{items_.size(), seats, occupied};
}
