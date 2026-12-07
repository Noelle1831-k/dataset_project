#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::has(const string& eid) const {
    return items.find(eid) != items.end();
}

const Workspace& Registry::get(const string& eid) const {
    const auto found = items.find(eid);
    if (found == items.end()) {
        throw EngineError(Status::NotFound);
    }
    return found->second;
}

void Registry::add(const Workspace& workspace) {
    if (!items.emplace(workspace.eid, workspace).second) {
        throw EngineError(Status::Dup);
    }
}

void Registry::put(const Workspace& workspace) {
    items[workspace.eid] = workspace;
}

void Registry::remove(const string& eid) {
    items.erase(eid);
}

vector<Workspace> Registry::all() const {
    vector<Workspace> output;
    output.reserve(items.size());
    for (const auto& pair : items) {
        output.push_back(pair.second);
    }
    return output;
}

size_t Registry::count() const {
    return items.size();
}

i64 Registry::totalLines() const {
    i64 total = 0;
    for (const auto& pair : items) {
        total += pair.second.lines;
    }
    return total;
}

vector<pair<string, i64>> Registry::statusCounts() const {
    vector<pair<string, i64>> buckets;
    buckets.push_back(make_pair(STATUS_OPEN, 0));
    buckets.push_back(make_pair(STATUS_REVIEW, 0));
    buckets.push_back(make_pair(STATUS_MERGED, 0));
    for (const auto& pair : items) {
        for (auto& bucket : buckets) {
            if (bucket.first == pair.second.status) {
                bucket.second += 1;
                break;
            }
        }
    }
    return buckets;
}

}  // namespace engine
