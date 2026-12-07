#include "app.hpp"

int store_count(const Store &st) {
    return static_cast<int>(st.routes.size());
}

bool store_has(const Store &st, const string &rid) {
    return st.routes.find(rid) != st.routes.end();
}

Leg *store_get(Store &st, const string &rid) {
    map<string, Leg>::iterator it = st.routes.find(rid);
    if (it == st.routes.end()) {
        return NULL;
    }
    return &it->second;
}

Leg &store_need(Store &st, const string &rid) {
    Leg *leg = store_get(st, rid);
    if (leg == NULL) {
        throw AppError("NOENT");
    }
    return *leg;
}

vector<string> store_ids(const Store &st) {
    vector<string> ids;
    for (map<string, Leg>::const_iterator it = st.routes.begin();
         it != st.routes.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

void store_insert(Store &st, const Leg &leg) {
    Leg copy = leg;
    if (copy.seq < 0) {
        st.sequence += 1;
        copy.seq = st.sequence;
    }
    st.routes[copy.id] = copy;
}

Leg store_remove(Store &st, const string &rid) {
    Leg leg = st.routes[rid];
    st.routes.erase(rid);
    return leg;
}

void store_record(Store &st, const HistoryEntry &entry) {
    st.history.push_back(entry);
    while (static_cast<int>(st.history.size()) > HISTORY_MAX) {
        st.history.erase(st.history.begin());
    }
}
