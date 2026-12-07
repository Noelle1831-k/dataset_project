#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Registry &reg) {
    snapshots.push_back(reg.snapshot());
}

void Journal::dropLast() {
    if (!snapshots.empty()) snapshots.pop_back();
}

string Journal::rollback(Registry &reg, i64 count) {
    if (snapshots.empty()) return "ERR EMPTY";
    if (count < 1 || count > static_cast<i64>(snapshots.size())) {
        return "ERR RANGE n=" + to_string(count);
    }
    vector<Monster> chosen;
    for (i64 index = 0; index < count; ++index) {
        chosen = snapshots.back();
        snapshots.pop_back();
    }
    reg.restore(chosen);
    return "OK ROLLBACK restored=" + to_string(count) + " total=" + to_string(reg.size());
}
