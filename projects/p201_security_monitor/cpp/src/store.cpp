#include "app.hpp"

#include <string>
#include <vector>

namespace mon {

Flow makeFlow(int id, const std::string &src, const std::string &dst, int port, long long bytes, int flags) {
    Flow flow;
    flow.id = id;
    flow.src = src;
    flow.dst = dst;
    flow.port = port;
    flow.bytes = bytes;
    flow.flags = flags;
    return flow;
}

int volumeComponent(long long bytes) {
    long long volume = bytes / 4096;
    if (volume > 40) {
        volume = 40;
    }
    return static_cast<int>(volume);
}

int riskScore(const Flow &flow) {
    int score = volumeComponent(flow.bytes);
    if (flow.flags & FLAG_AUTHFAIL) {
        score += 30;
    }
    if (flow.flags & FLAG_EXTERNAL) {
        score += 20;
    }
    if (flow.flags & FLAG_BULK) {
        score += 10;
    }
    if (flow.port <= 1023) {
        score += 10;
    }
    if (flow.flags & FLAG_INBOUND) {
        score += 5;
    }
    if (score > 100) {
        score = 100;
    }
    return score;
}

std::string riskBand(int score) {
    if (score >= 70) {
        return "CRITICAL";
    }
    if (score >= 45) {
        return "HIGH";
    }
    if (score >= 20) {
        return "MEDIUM";
    }
    return "LOW";
}

void storeInit(Store &store) {
    store.flows.clear();
    store.order = 0;
}

bool storeHas(const Store &store, int id) {
    return store.flows.find(id) != store.flows.end();
}

Flow *storeGet(Store &store, int id) {
    std::map<int, Flow>::iterator it = store.flows.find(id);
    if (it == store.flows.end()) {
        return nullptr;
    }
    return &it->second;
}

const Flow *storeGetConst(const Store &store, int id) {
    std::map<int, Flow>::const_iterator it = store.flows.find(id);
    if (it == store.flows.end()) {
        return nullptr;
    }
    return &it->second;
}

void storeInsert(Store &store, const Flow &flow) {
    store.flows[flow.id] = flow;
    store.order += 1;
}

bool storeRemove(Store &store, int id) {
    std::map<int, Flow>::iterator it = store.flows.find(id);
    if (it == store.flows.end()) {
        return false;
    }
    store.flows.erase(it);
    return true;
}

std::vector<Flow> storeAll(const Store &store) {
    std::vector<Flow> out;
    for (std::map<int, Flow>::const_iterator it = store.flows.begin(); it != store.flows.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

std::vector<int> storeIds(const Store &store) {
    std::vector<int> ids;
    for (std::map<int, Flow>::const_iterator it = store.flows.begin(); it != store.flows.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

}  // namespace mon
