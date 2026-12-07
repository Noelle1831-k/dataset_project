#include "app.hpp"

using namespace std;

Asset::Asset() : weight(0) {}

Asset::Asset(const string &id, const string &group, int score,
             const vector<string> &labels)
    : asset_id(id), category(group), weight(score), tags(labels) {}

Asset Asset::Clone() const {
    return Asset(asset_id, category, weight, tags);
}

int Store::Count() const {
    return static_cast<int>(assets.size());
}

bool Store::Has(const string &asset_id) const {
    return assets.find(asset_id) != assets.end();
}

Asset *Store::Get(const string &asset_id) {
    map<string, Asset>::iterator found = assets.find(asset_id);
    if (found == assets.end()) {
        return NULL;
    }
    return &found->second;
}

bool Store::Insert(const Asset &asset) {
    if (Has(asset.asset_id)) {
        return false;
    }
    assets[asset.asset_id] = asset;
    return true;
}

bool Store::Remove(const string &asset_id) {
    if (!Has(asset_id)) {
        return false;
    }
    assets.erase(asset_id);
    return true;
}

vector<Asset> Store::Ordered() const {
    vector<Asset> records;
    for (map<string, Asset>::const_iterator it = assets.begin();
         it != assets.end(); ++it) {
        records.push_back(it->second);
    }
    return records;
}

vector<Asset> Store::Snapshot() const {
    vector<Asset> records = Ordered();
    for (size_t index = 0; index < records.size(); ++index) {
        records[index] = records[index].Clone();
    }
    return records;
}

void Store::Restore(const vector<Asset> &records) {
    assets.clear();
    for (const Asset &record : records) {
        Asset copy = record.Clone();
        assets[copy.asset_id] = copy;
    }
}
