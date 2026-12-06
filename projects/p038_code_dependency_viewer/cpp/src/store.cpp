#include "app.hpp"

using namespace std;

bool has_module(const Store &st, const string &id) {
    return st.mods.find(id) != st.mods.end();
}

const Module *get_module(const Store &st, const string &id) {
    map<string, Module>::const_iterator it = st.mods.find(id);
    if (it == st.mods.end()) {
        return NULL;
    }
    return &it->second;
}

size_t module_count(const Store &st) {
    return st.mods.size();
}

void add_module(Store &st, const string &id, const string &name,
                const string &kind, long long lines) {
    Module m;
    m.id = id;
    m.name = name;
    m.kind = kind;
    m.lines = lines;
    st.mods[id] = m;
    st.order.push_back(id);
}

void del_module(Store &st, const string &id) {
    st.mods.erase(id);
    size_t i = 0;
    while (i < st.order.size()) {
        if (st.order[i] == id) {
            st.order.erase(st.order.begin() + (long)i);
            break;
        }
        i += 1;
    }
}

int edge_index(const Store &st, const string &a, const string &b) {
    for (size_t i = 0; i < st.edges.size(); i += 1) {
        if (st.edges[i].first == a && st.edges[i].second == b) {
            return (int)i;
        }
    }
    return -1;
}

void add_edge(Store &st, const string &a, const string &b) {
    st.edges.push_back(make_pair(a, b));
}

int drop_incident(Store &st, const string &mid) {
    vector<pair<string, string> > keep;
    int removed = 0;
    for (size_t i = 0; i < st.edges.size(); i += 1) {
        pair<string, string> e = st.edges[i];
        if (e.first == mid || e.second == mid) {
            removed += 1;
        } else {
            keep.push_back(e);
        }
    }
    st.edges = keep;
    return removed;
}

vector<string> sorted_ids(const Store &st) {
    vector<string> out;
    for (map<string, Module>::const_iterator it = st.mods.begin(); it != st.mods.end(); ++it) {
        out.push_back(it->first);
    }
    sort(out.begin(), out.end());
    return out;
}

Store clone_store(const Store &st) {
    Store other;
    for (size_t i = 0; i < st.order.size(); i += 1) {
        const string &mid = st.order[i];
        Module m = st.mods.at(mid);
        other.mods[mid] = m;
        other.order.push_back(mid);
    }
    for (size_t i = 0; i < st.edges.size(); i += 1) {
        other.edges.push_back(st.edges[i]);
    }
    return other;
}
