#include "common.hpp"

namespace engine {

using namespace std;

void JournalLog::record(const string &kind, const string &car_id,
                        const Car *previous, size_t result_count) {
    if (actions_.size() >= 512) {
        actions_.pop_front();
    }
    Action action;
    action.kind = kind;
    action.car_id = car_id;
    action.has_previous = previous != nullptr;
    if (previous != nullptr) {
        action.previous = *previous;
    }
    action.result_count = result_count;
    actions_.push_back(action);
}

size_t JournalLog::remaining() const {
    return actions_.size();
}

vector<string> JournalLog::rollback(int steps, Repository &repository) {
    if (steps < 1 || static_cast<size_t>(steps) > actions_.size()) {
        throw Fault("ROLLBACK");
    }
    for (int count = 0; count < steps; ++count) {
        Action action = actions_.back();
        actions_.pop_back();
        if (!action.has_previous) {
            repository.remove(action.car_id);
        } else {
            repository.restore(action.previous);
        }
        repository.truncate_results(action.result_count);
    }
    return {"OK ROLLBACK steps=" + to_string(steps)
        + " remaining=" + to_string(actions_.size())};
}

} // namespace engine
