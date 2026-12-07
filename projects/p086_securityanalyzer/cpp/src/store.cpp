#include "app.hpp"

using namespace std;

void Store::reset() {
    assets.clear();
    vulns.clear();
}

bool Store::addAsset(const Asset &asset) {
    if (assets.find(asset.aid) != assets.end()) {
        return false;
    }
    assets[asset.aid] = asset;
    return true;
}

bool Store::addVuln(const Vuln &vuln) {
    if (vulns.find(vuln.vid) != vulns.end()) {
        return false;
    }
    vulns[vuln.vid] = vuln;
    return true;
}

Asset *Store::asset(const string &aid) {
    map<string, Asset>::iterator it = assets.find(aid);
    if (it == assets.end()) {
        return NULL;
    }
    return &it->second;
}

Vuln *Store::vuln(const string &vid) {
    map<string, Vuln>::iterator it = vulns.find(vid);
    if (it == vulns.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::dropAsset(const string &aid) {
    return assets.erase(aid) > 0;
}

bool Store::dropVuln(const string &vid) {
    return vulns.erase(vid) > 0;
}

vector<string> Store::assetIds() {
    vector<string> ids;
    for (map<string, Asset>::iterator it = assets.begin(); it != assets.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

vector<string> Store::vulnIds() {
    vector<string> ids;
    for (map<string, Vuln>::iterator it = vulns.begin(); it != vulns.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

int Store::assetCount() {
    return static_cast<int>(assets.size());
}

int Store::vulnCount() {
    return static_cast<int>(vulns.size());
}
