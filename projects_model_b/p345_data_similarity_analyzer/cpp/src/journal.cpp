#include "common.hpp"
using namespace std;
namespace engine {
Journal::Journal() {
    snapshots.push_back(Snapshot{"BASE", {}});
}
void Journal::Record(const string& action, const map<string, vector<string>>& state) {
    snapshots.push_back(Snapshot{action, state});
}
int Journal::Version() const {
    return static_cast<int>(snapshots.size()) - 1;
}
Status Journal::Rollback(int steps, map<string, vector<string>>& restored, int& version) {
    if (steps < 0 || steps >= static_cast<int>(snapshots.size())) {
        return Status::Range;
    }
    int target = static_cast<int>(snapshots.size()) - 1 - steps;
    restored = snapshots[target].state;
    snapshots.resize(static_cast<size_t>(target) + 1);
    version = target;
    return Status::Ok;
}
}
