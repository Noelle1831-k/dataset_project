#include "app.hpp"

using namespace std;

Record make_record(int id, const string &project, const string &module,
                   const string &sev, long long ts, const string &msg) {
    Record rec;
    rec.id = id;
    rec.project = project;
    rec.module = module;
    rec.sev = sev;
    rec.ts = ts;
    rec.msg = msg;
    rec.status = "open";
    return rec;
}

bool store_has(const Store &store, int id) {
    return store.items.find(id) != store.items.end();
}

Record *store_get(Store &store, int id) {
    map<int, Record>::iterator it = store.items.find(id);
    if (it == store.items.end()) {
        return NULL;
    }
    return &it->second;
}

bool store_is_full(const Store &store) {
    return store.items.size() >= 1000;
}

void store_put(Store &store, const Record &rec) {
    store.items[rec.id] = rec;
}

bool store_drop(Store &store, int id, Record &out) {
    map<int, Record>::iterator it = store.items.find(id);
    if (it == store.items.end()) {
        return false;
    }
    out = it->second;
    store.items.erase(it);
    return true;
}

vector<int> store_ids(const Store &store) {
    vector<int> ids;
    for (map<int, Record>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

vector<int> store_filter_ids(const Store &store, const string &project,
                             const string &sev, const string &status,
                             const string &tag) {
    vector<int> ids;
    for (map<int, Record>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        const Record &rec = it->second;
        if (project != "*" && rec.project != project) {
            continue;
        }
        if (sev != "*" && rec.sev != sev) {
            continue;
        }
        if (status != "*" && rec.status != status) {
            continue;
        }
        if (tag != "*") {
            bool found = false;
            for (size_t i = 0; i < rec.tags.size(); ++i) {
                if (rec.tags[i] == tag) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                continue;
            }
        }
        ids.push_back(it->first);
    }
    return ids;
}

vector<string> store_projects(const Store &store) {
    vector<string> names;
    for (map<int, Record>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        const string &name = it->second.project;
        bool seen = false;
        for (size_t i = 0; i < names.size(); ++i) {
            if (names[i] == name) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            names.push_back(name);
        }
    }
    sort(names.begin(), names.end());
    return names;
}
