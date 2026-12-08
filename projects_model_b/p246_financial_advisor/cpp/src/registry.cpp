#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

void engine::reg_init(Registry &registry) {
    registry.clients.clear();
}

Status engine::reg_add(Registry &registry, const Client &client) {
    registry.clients[client.cid] = client;
    return Status::Ok;
}

Client *engine::reg_find(Registry &registry, const string &cid) {
    auto it = registry.clients.find(cid);
    return it == registry.clients.end() ? nullptr : &it->second;
}

const Client *engine::reg_find(const Registry &registry, const string &cid) {
    auto it = registry.clients.find(cid);
    return it == registry.clients.end() ? nullptr : &it->second;
}

int engine::reg_count(const Registry &registry) {
    return static_cast<int>(registry.clients.size());
}

vector<const Client *> engine::reg_ordered(const Registry &registry) {
    vector<string> keys;
    keys.reserve(registry.clients.size());
    for (const auto &entry : registry.clients) {
        keys.push_back(entry.first);
    }
    sort(keys.begin(), keys.end());
    vector<const Client *> rows;
    rows.reserve(keys.size());
    for (const string &key : keys) {
        rows.push_back(&registry.clients.at(key));
    }
    return rows;
}

Snapshot engine::reg_snapshot(const Registry &registry) {
    Snapshot snapshot;
    for (const Client *client : reg_ordered(registry)) {
        snapshot.clients.push_back(*client);
    }
    return snapshot;
}

void engine::reg_restore(Registry &registry, const Snapshot &snapshot) {
    registry.clients.clear();
    for (const Client &client : snapshot.clients) {
        registry.clients[client.cid] = client;
    }
}
