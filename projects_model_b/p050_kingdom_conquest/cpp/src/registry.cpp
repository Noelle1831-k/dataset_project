#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::initialized() const {
    return state.inited;
}

void Registry::start(i64 gold, i64 food, i64 wood, i64 pop, i64 land) {
    state = newState(gold, food, wood, pop, land);
}

bool Registry::owns(i64 tid) const {
    return isOwned(state, tid);
}

void Registry::annex(i64 tid, i64 extraLand) {
    if (!isOwned(state, tid)) {
        state.owned.push_back(tid);
    }
    state.land += extraLand;
}

i64 Registry::troops() const {
    return troopTotal(state);
}

i64 Registry::capacity() const {
    return armyCapacity(state);
}

i64 Registry::buildingCount() const {
    return state.farm + state.market + state.lumber + state.barracks;
}

void Registry::bump(const string &counter) {
    if (counter == "wins") {
        state.wins += 1;
    } else if (counter == "losses") {
        state.losses += 1;
    } else if (counter == "marches") {
        state.marches += 1;
    } else if (counter == "develops") {
        state.develops += 1;
    } else if (counter == "steps") {
        state.steps += 1;
    } else if (counter == "undos") {
        state.undos += 1;
    }
}

vector<Province> Registry::provinceRows() const {
    vector<Province> rows;
    for (const Province &row : WORLD) {
        if (isOwned(state, row.id)) {
            rows.push_back(row);
        }
    }
    return rows;
}

}  // namespace engine
