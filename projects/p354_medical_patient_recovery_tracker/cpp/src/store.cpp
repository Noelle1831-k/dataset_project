#include "app.hpp"

Patient make_patient(const std::string &pid, const std::string &name,
                     long long age, const std::string &plan,
                     long long adh, long long phy, long long fol) {
    Patient record;
    record.id = pid;
    record.name = name;
    record.plan = plan;
    record.age = age;
    record.adh = adh;
    record.phy = phy;
    record.fol = fol;
    return record;
}

long long score_of(const Patient &record) {
    long long total = record.adh * 4 + record.phy * 3 + record.fol * 3;
    return total / 10;
}

std::string tier_of(long long score) {
    if (score >= 9000) {
        return "A";
    }
    if (score >= 7500) {
        return "B";
    }
    if (score >= 6000) {
        return "C";
    }
    return "D";
}

bool store_has(const Store &store, const std::string &pid) {
    return store.by_id.find(pid) != store.by_id.end();
}

Patient *store_get(Store &store, const std::string &pid) {
    std::map<std::string, Patient>::iterator it = store.by_id.find(pid);
    if (it == store.by_id.end()) {
        return NULL;
    }
    return &it->second;
}

void store_sort_ids(Store &store) {
    std::vector<std::string> &ids = store.order;
    for (size_t i = 1; i < ids.size(); i++) {
        std::string key = ids[i];
        size_t j = i;
        while (j > 0 && ids[j - 1] > key) {
            ids[j] = ids[j - 1];
            j--;
        }
        ids[j] = key;
    }
}

bool store_insert(Store &store, const Patient &record) {
    if (store_has(store, record.id)) {
        return false;
    }
    store.by_id[record.id] = record;
    store.order.push_back(record.id);
    store_sort_ids(store);
    return true;
}

bool store_remove(Store &store, const std::string &pid, Patient &out) {
    std::map<std::string, Patient>::iterator it = store.by_id.find(pid);
    if (it == store.by_id.end()) {
        return false;
    }
    out = it->second;
    store.by_id.erase(it);
    size_t index = 0;
    while (index < store.order.size()) {
        if (store.order[index] == pid) {
            store.order.erase(store.order.begin() + static_cast<long>(index));
            break;
        }
        index++;
    }
    return true;
}

std::vector<Patient> store_records(const Store &store) {
    std::vector<Patient> out;
    for (size_t i = 0; i < store.order.size(); i++) {
        std::map<std::string, Patient>::const_iterator it =
            store.by_id.find(store.order[i]);
        if (it != store.by_id.end()) {
            out.push_back(it->second);
        }
    }
    return out;
}

std::vector<Patient> store_filter_plan(const Store &store, const std::string &plan) {
    std::vector<Patient> picked;
    std::vector<Patient> all = store_records(store);
    for (size_t i = 0; i < all.size(); i++) {
        if (plan == "*" || all[i].plan == plan) {
            picked.push_back(all[i]);
        }
    }
    return picked;
}

long long field_value(const Patient &record, const std::string &field) {
    if (field == "score") {
        return score_of(record);
    }
    if (field == "age") {
        return record.age;
    }
    if (field == "adh") {
        return record.adh;
    }
    if (field == "phy") {
        return record.phy;
    }
    return record.fol;
}
