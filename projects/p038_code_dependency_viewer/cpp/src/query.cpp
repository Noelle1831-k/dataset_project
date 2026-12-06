#include "app.hpp"

using namespace std;

vector<string> out_neighbors(const Store &st, const string &mid) {
    vector<string> out;
    for (size_t i = 0; i < st.edges.size(); i += 1) {
        if (st.edges[i].first == mid) {
            out.push_back(st.edges[i].second);
        }
    }
    sort(out.begin(), out.end());
    return out;
}

vector<string> in_neighbors(const Store &st, const string &mid) {
    vector<string> out;
    for (size_t i = 0; i < st.edges.size(); i += 1) {
        if (st.edges[i].second == mid) {
            out.push_back(st.edges[i].first);
        }
    }
    sort(out.begin(), out.end());
    return out;
}

bool bfs_path(const Store &st, const string &a, const string &b, vector<string> &path) {
    path.clear();
    if (a == b) {
        path.push_back(a);
        return true;
    }
    map<string, string> prev;
    set<string> seen;
    prev[a] = "";
    seen.insert(a);
    vector<string> queue;
    queue.push_back(a);
    size_t head = 0;
    while (head < queue.size()) {
        string cur = queue[head];
        head += 1;
        vector<string> nbs = out_neighbors(st, cur);
        for (size_t i = 0; i < nbs.size(); i += 1) {
            const string &nb = nbs[i];
            if (seen.find(nb) != seen.end()) {
                continue;
            }
            seen.insert(nb);
            prev[nb] = cur;
            if (nb == b) {
                string node = cur;
                path.push_back(nb);
                while (true) {
                    path.push_back(node);
                    if (node == a) {
                        break;
                    }
                    node = prev[node];
                }
                reverse(path.begin(), path.end());
                return true;
            }
            queue.push_back(nb);
        }
    }
    return false;
}

vector<string> impact_set(const Store &st, const string &mid) {
    set<string> seen;
    seen.insert(mid);
    vector<string> queue;
    queue.push_back(mid);
    size_t head = 0;
    while (head < queue.size()) {
        string cur = queue[head];
        head += 1;
        vector<string> nbs = in_neighbors(st, cur);
        for (size_t i = 0; i < nbs.size(); i += 1) {
            if (seen.find(nbs[i]) != seen.end()) {
                continue;
            }
            seen.insert(nbs[i]);
            queue.push_back(nbs[i]);
        }
    }
    vector<string> out;
    for (set<string>::iterator it = seen.begin(); it != seen.end(); ++it) {
        if (*it != mid) {
            out.push_back(*it);
        }
    }
    sort(out.begin(), out.end());
    return out;
}

pair<int, int> degrees(const Store &st, const string &mid) {
    int ind = 0;
    int outd = 0;
    for (size_t i = 0; i < st.edges.size(); i += 1) {
        if (st.edges[i].second == mid) {
            ind += 1;
        }
        if (st.edges[i].first == mid) {
            outd += 1;
        }
    }
    return make_pair(ind, outd);
}

vector<Module> list_mods(const Store &st, const string &kind) {
    vector<Module> rows;
    vector<string> ids = sorted_ids(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Module *m = get_module(st, ids[i]);
        if (m == NULL) {
            continue;
        }
        if (kind != "ALL" && m->kind != kind) {
            continue;
        }
        rows.push_back(*m);
    }
    return rows;
}
