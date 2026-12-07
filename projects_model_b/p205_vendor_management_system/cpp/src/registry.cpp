#include "common.hpp"

using namespace std;
using namespace engine;

Repository::Repository() : seq(0), totalSpend(0), added(0), removed(0) {
    statusCounts[domain::STATUS_ACTIVE] = 0;
    statusCounts[domain::STATUS_PROBATION] = 0;
    statusCounts[domain::STATUS_SUSPENDED] = 0;
}

i64 Repository::nextSeq() {
    seq += 1;
    return seq;
}

bool Repository::has(const string &vid) const {
    return vendors.find(vid) != vendors.end();
}

Vendor *Repository::get(const string &vid) {
    auto it = vendors.find(vid);
    if (it == vendors.end()) {
        return nullptr;
    }
    return &it->second;
}

void Repository::insert(const Vendor &vendor) {
    vendors[vendor.vid] = vendor;
    totalSpend += vendor.spend;
    statusCounts[vendor.status] += 1;
    added += 1;
}

bool Repository::drop(const string &vid) {
    auto it = vendors.find(vid);
    if (it == vendors.end()) {
        return false;
    }
    totalSpend -= it->second.spend;
    statusCounts[it->second.status] -= 1;
    vendors.erase(it);
    removed += 1;
    return true;
}

void Repository::restatus(Vendor &vendor, const string &newStatus) {
    if (vendor.status == newStatus) {
        return;
    }
    statusCounts[vendor.status] -= 1;
    statusCounts[newStatus] += 1;
    vendor.status = newStatus;
}

void Repository::respend(Vendor &vendor, i64 newSpend) {
    totalSpend += newSpend - vendor.spend;
    vendor.spend = newSpend;
}

int Repository::count() const {
    return static_cast<int>(vendors.size());
}

vector<Vendor> Repository::ordered() const {
    vector<Vendor> rows;
    rows.reserve(vendors.size());
    for (const auto &entry : vendors) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Vendor &left, const Vendor &right) {
        return left.vid < right.vid;
    });
    return rows;
}

vector<Vendor> Repository::snapshot() const {
    return ordered();
}

void Repository::restore(const vector<Vendor> &snapshotRows) {
    vendors.clear();
    totalSpend = 0;
    statusCounts[domain::STATUS_ACTIVE] = 0;
    statusCounts[domain::STATUS_PROBATION] = 0;
    statusCounts[domain::STATUS_SUSPENDED] = 0;
    for (size_t index = 0; index < snapshotRows.size(); ++index) {
        const Vendor &row = snapshotRows[index];
        vendors[row.vid] = row;
        totalSpend += row.spend;
        statusCounts[row.status] += 1;
    }
}

i64 Repository::spendTotal() const {
    return totalSpend;
}

i64 Repository::statusCount(const string &status) const {
    auto it = statusCounts.find(status);
    if (it == statusCounts.end()) {
        return 0;
    }
    return it->second;
}
