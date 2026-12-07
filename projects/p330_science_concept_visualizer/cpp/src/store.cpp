#include "app.hpp"

std::string edge_key(const std::string &a, const std::string &b) {
    return a + "\x1f" + b;
}

void split_edge_key(const std::string &key, std::string &a, std::string &b) {
    size_t mark = key.find('\x1f');
    if (mark == std::string::npos) {
        a = key;
        b.clear();
        return;
    }
    a = key.substr(0, mark);
    b = key.substr(mark + 1);
}

bool Store::has(const std::string &sid) const {
    return scenes.count(sid) > 0;
}

Scene *Store::find(const std::string &sid) {
    std::map<std::string, Scene>::iterator it = scenes.find(sid);
    if (it == scenes.end()) {
        return NULL;
    }
    return &it->second;
}

const Scene *Store::find(const std::string &sid) const {
    std::map<std::string, Scene>::const_iterator it = scenes.find(sid);
    if (it == scenes.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::put(const Scene &scene) {
    scenes[scene.sid] = scene;
}

bool Store::remove(const std::string &sid) {
    if (scenes.count(sid) == 0) {
        return false;
    }
    scenes.erase(sid);
    std::vector<std::string> dead;
    for (std::map<std::string, int>::iterator it = edges.begin();
         it != edges.end(); ++it) {
        std::string a;
        std::string b;
        split_edge_key(it->first, a, b);
        if (a == sid || b == sid) {
            dead.push_back(it->first);
        }
    }
    for (size_t index = 0; index < dead.size(); index += 1) {
        edges.erase(dead[index]);
    }
    return true;
}

void Store::set_edge(const std::string &a, const std::string &b, int weight) {
    edges[edge_key(a, b)] = weight;
}

int Store::degree(const std::string &sid) const {
    int total = 0;
    for (std::map<std::string, int>::const_iterator it = edges.begin();
         it != edges.end(); ++it) {
        std::string a;
        std::string b;
        split_edge_key(it->first, a, b);
        if (a == sid) {
            total += it->second;
        } else if (b == sid) {
            total += it->second;
        }
    }
    return total;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> rows;
    for (std::map<std::string, Scene>::const_iterator it = scenes.begin();
         it != scenes.end(); ++it) {
        rows.push_back(it->first);
    }
    return rows;
}

std::vector<EdgeRow> Store::edge_rows() const {
    std::vector<EdgeRow> rows;
    for (std::map<std::string, int>::const_iterator it = edges.begin();
         it != edges.end(); ++it) {
        EdgeRow row;
        split_edge_key(it->first, row.a, row.b);
        row.weight = it->second;
        rows.push_back(row);
    }
    return rows;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.scenes = scenes;
    snap.edges = edges;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    scenes = snap.scenes;
    edges = snap.edges;
}

void History::record(const Store &store) {
    if (stack.size() >= 48) {
        stack.erase(stack.begin());
    }
    stack.push_back(store.snapshot());
}


