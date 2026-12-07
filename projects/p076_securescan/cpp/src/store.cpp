#include "app.hpp"

using namespace std;

Store createStore() {
    Store store;
    store.nextAlertId = 1;
    return store;
}

Asset createAsset(int assetId, const string &name, const string &kind,
                  long long risk, long long baselineHash) {
    Asset asset;
    asset.assetId = assetId;
    asset.name = name;
    asset.kind = kind;
    asset.risk = risk;
    asset.baselineHash = baselineHash;
    asset.lastHash = baselineHash;
    asset.verifyCount = 0;
    asset.drift = 0;
    asset.tampered = 0;
    asset.findings = 0;
    asset.threatPoints = 0;
    asset.maxSeverity = 0;
    return asset;
}

Asset *findAsset(Store &store, int assetId) {
    for (size_t index = 0; index < store.assets.size(); index += 1) {
        if (store.assets[index].assetId == assetId) {
            return &store.assets[index];
        }
    }
    return nullptr;
}

const Asset *findAsset(const Store &store, int assetId) {
    for (size_t index = 0; index < store.assets.size(); index += 1) {
        if (store.assets[index].assetId == assetId) {
            return &store.assets[index];
        }
    }
    return nullptr;
}

void storeAddAsset(Store &store, const Asset &asset) {
    store.assets.push_back(asset);
}

bool storeRemoveAsset(Store &store, int assetId) {
    for (size_t index = 0; index < store.assets.size(); index += 1) {
        if (store.assets[index].assetId == assetId) {
            store.assets.erase(store.assets.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

Alert storeAddAlert(Store &store, int assetId, const string &kind,
                    long long severity, const string &detail) {
    Alert alert;
    alert.alertId = store.nextAlertId;
    alert.assetId = assetId;
    alert.kind = kind;
    alert.severity = severity;
    alert.detail = detail;
    store.nextAlertId += 1;
    store.alerts.push_back(alert);
    return alert;
}

int assetCount(const Store &store) {
    return static_cast<int>(store.assets.size());
}
