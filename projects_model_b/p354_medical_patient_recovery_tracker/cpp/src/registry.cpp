#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() {
    counts[kStatusActive] = 0;
    counts[kStatusHold] = 0;
    counts[kStatusDischarged] = 0;
}

i64 Registry::size() const {
    return static_cast<i64>(order.size());
}

bool Registry::exists(const std::string &pid) const {
    return store.find(pid) != store.end();
}

Patient *Registry::get(const std::string &pid) {
    auto found = store.find(pid);
    return found == store.end() ? nullptr : &found->second;
}

Patient &Registry::require_patient(const std::string &pid) {
    Patient *patient = get(pid);
    if (patient == nullptr) {
        throw EngineError(Status::NotFound);
    }
    return *patient;
}

Patient &Registry::insert(const Patient &patient) {
    store[patient.pid] = patient;
    order.push_back(patient.pid);
    counts[patient.status] += 1;
    return store[patient.pid];
}

Patient &Registry::restore(const Patient &snapshot) {
    store[snapshot.pid] = snapshot.clone();
    return store[snapshot.pid];
}

void Registry::retally() {
    for (auto &entry : counts) {
        entry.second = 0;
    }
    for (size_t index = 0; index < order.size(); ++index) {
        Patient *patient = get(order[index]);
        if (patient != nullptr) {
            counts[patient->status] += 1;
        }
    }
}

void Registry::mark_status(const std::string &old_status, const std::string &new_status) {
    if (counts.find(old_status) != counts.end()) {
        counts[old_status] -= 1;
    }
    if (counts.find(new_status) != counts.end()) {
        counts[new_status] += 1;
    }
}

std::vector<Patient *> Registry::scan() {
    vector<Patient *> rows;
    for (size_t index = 0; index < order.size(); ++index) {
        Patient *patient = get(order[index]);
        if (patient != nullptr) {
            rows.push_back(patient);
        }
    }
    return rows;
}

bool Registry::remove(const std::string &pid) {
    auto found = store.find(pid);
    if (found == store.end()) {
        return false;
    }
    string status = found->second.status;
    store.erase(found);
    for (size_t index = 0; index < order.size(); ++index) {
        if (order[index] == pid) {
            order.erase(order.begin() + static_cast<long>(index));
            break;
        }
    }
    counts[status] -= 1;
    return true;
}

i64 Registry::index_of(const std::string &pid) const {
    for (size_t index = 0; index < order.size(); ++index) {
        if (order[index] == pid) {
            return static_cast<i64>(index);
        }
    }
    return -1;
}

i64 Registry::count_for(const std::string &status) {
    auto found = counts.find(status);
    return found == counts.end() ? 0 : found->second;
}
