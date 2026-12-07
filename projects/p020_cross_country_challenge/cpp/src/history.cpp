#include "app.hpp"

using namespace std;

History::History() : snapshots() {
}

size_t History::depth() const {
    return snapshots.size();
}

bool History::push(const Race &race) {
    if (snapshots.size() >= static_cast<size_t>(MAX_HISTORY)) {
        return false;
    }
    snapshots.push_back(race);
    return true;
}

string History::undo(const vector<string> &args, Race &race) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    long long count = 0;
    if (!parseInteger(args[0], count)) {
        return "ERR TYPE";
    }
    if (count < 1 || count > static_cast<long long>(snapshots.size())) {
        return "ERR UNDO_RANGE";
    }
    size_t remove_from = snapshots.size() - static_cast<size_t>(count);
    Race target = snapshots[remove_from];
    snapshots.erase(snapshots.begin() + static_cast<long>(remove_from),
                    snapshots.end());
    race = target;
    size_t depth_now = snapshots.size();
    if (!target.initialized) {
        return "OK UNDO " + to_string(count) + " 0 0 " +
               to_string(depth_now);
    }
    return "OK UNDO " + to_string(count) + " " + to_string(target.clock) +
           " " + to_string(target.vehicles.size()) + " " +
           to_string(depth_now);
}
