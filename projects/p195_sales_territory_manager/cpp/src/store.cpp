#include "app.hpp"

namespace store {

Rep *find_rep(Store &st, const std::string &rid) {
    for (std::size_t i = 0; i < st.reps.size(); i += 1) {
        if (st.reps[i].rid == rid) {
            return &st.reps[i];
        }
    }
    return nullptr;
}

Terr *find_terr(Store &st, const std::string &tid) {
    for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
        if (st.terrs[i].tid == tid) {
            return &st.terrs[i];
        }
    }
    return nullptr;
}

std::vector<Terr *> assigned_terrs(Store &st, const std::string &rid) {
    std::vector<Terr *> out;
    for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
        if (st.terrs[i].rep == rid) {
            out.push_back(&st.terrs[i]);
        }
    }
    return out;
}

void add_rep(Store &st, const std::string &rid, const std::string &name) {
    Rep item;
    item.rid = rid;
    item.name = name;
    item.active = true;
    st.reps.push_back(item);
}

void add_terr(Store &st, const std::string &tid, const std::string &name, long long quota, const std::string &region) {
    Terr item;
    item.tid = tid;
    item.name = name;
    item.quota = quota;
    item.region = region;
    item.sales = 0;
    item.rep = "";
    st.terrs.push_back(item);
}

bool drop_rep(Store &st, const std::string &rid) {
    bool found = false;
    for (std::size_t i = 0; i < st.terrs.size(); i += 1) {
        if (st.terrs[i].rep == rid) {
            st.terrs[i].rep = "";
        }
    }
    for (std::size_t i = 0; i < st.reps.size(); i += 1) {
        if (st.reps[i].rid == rid) {
            st.reps.erase(st.reps.begin() + static_cast<long>(i));
            found = true;
            break;
        }
    }
    return found;
}

Snapshot snapshot(const Store &st) {
    Snapshot snap;
    snap.reps = st.reps;
    snap.terrs = st.terrs;
    return snap;
}

void restore(Store &st, const Snapshot &snap) {
    st.reps = snap.reps;
    st.terrs = snap.terrs;
}

}
