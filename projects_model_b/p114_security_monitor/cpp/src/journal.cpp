#include "common.hpp"

namespace engine {

using namespace std;

Journal::Journal() {
    states.push_back({});
    version = 0;
}

void Journal::commit(const map<string, Node> &state) {
    version += 1;
    if (static_cast<size_t>(version) < states.size()) {
        states.resize(static_cast<size_t>(version));
    }
    states.push_back(state);
}

map<string, Node> Journal::rollback(i64 target) {
    if (target < 0 || target > version || static_cast<size_t>(target) >= states.size()) {
        throw Error{Status::NoRev};
    }
    map<string, Node> state = states[static_cast<size_t>(target)];
    states.resize(static_cast<size_t>(target + 1));
    version = target;
    return state;
}

} // namespace engine
