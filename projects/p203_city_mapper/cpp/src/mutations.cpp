#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

vector<string> applyAdd(Store &store, History &history, int mode, const string &src, const string &dst, long long dist, long long dur) {
    if (storeSize(store) >= CAPACITY) {
        return vector<string>{"ERR CAPACITY"};
    }
    Leg *leg = storeAlloc(store, mode, src, dst, dist, dur);
    historyRecordAdd(history, *leg);
    return vector<string>{"OK " + to_string(leg->id)};
}

vector<string> applyUpdate(Store &store, History &history, int legId, long long dist, long long dur) {
    Leg *leg = storeFind(store, legId);
    if (leg == nullptr) {
        return vector<string>{"ERR NOT_FOUND"};
    }
    historyRecordUpdate(history, *leg);
    leg->dist = dist;
    leg->dur = dur;
    return vector<string>{"OK " + to_string(legId)};
}

vector<string> applyDelete(Store &store, History &history, int legId) {
    Leg *leg = storeFind(store, legId);
    if (leg == nullptr) {
        return vector<string>{"ERR NOT_FOUND"};
    }
    historyRecordDelete(history, *leg);
    storeDrop(store, legId);
    return vector<string>{"OK " + to_string(legId)};
}
