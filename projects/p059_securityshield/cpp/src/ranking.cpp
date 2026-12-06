#include "app.hpp"

int scoreDevice(State &state, const Device &dev) {
    int total = classBase(dev.cls) + dev.crit * 30;
    std::vector<Vuln *> vulns;
    deviceVulns(state, dev.id, vulns);
    for (size_t i = 0; i < vulns.size(); i += 1) {
        if (vulns[i]->patched) {
            total += 5;
        } else {
            total += vulns[i]->sev * 20 + vulns[i]->cvss / 100;
        }
    }
    total += 15 * verdictCount(state, dev.id, "BLOCK");
    total += 5 * verdictCount(state, dev.id, "DENY");
    return total;
}

std::vector<std::pair<std::string, int> > scoreAll(State &state) {
    std::vector<std::pair<std::string, int> > pairs;
    for (size_t i = 0; i < state.devices.size(); i += 1) {
        int score = scoreDevice(state, state.devices[i]);
        pairs.push_back(std::make_pair(state.devices[i].id, score));
    }
    return pairs;
}

bool pairBefore(const std::pair<std::string, int> &a,
                const std::pair<std::string, int> &b) {
    if (a.second != b.second) {
        return a.second > b.second;
    }
    return a.first < b.first;
}

std::vector<std::pair<std::string, int> > rankDevices(State &state, int k) {
    std::vector<std::pair<std::string, int> > pairs = scoreAll(state);
    std::sort(pairs.begin(), pairs.end(), pairBefore);
    int limit = k;
    if (limit > static_cast<int>(pairs.size())) {
        limit = static_cast<int>(pairs.size());
    }
    pairs.resize(static_cast<size_t>(limit));
    return pairs;
}
