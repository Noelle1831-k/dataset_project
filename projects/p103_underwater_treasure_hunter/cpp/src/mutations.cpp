#include "app.hpp"

#include <iostream>

State initCommand(int oxygen, int capacity) {
    State state = createState(oxygen, capacity);
    std::cout << "OK INIT oxygen=" << oxygen
              << " capacity=" << capacity << "\n";
    return state;
}

void diveCommand(State &state, const std::string &site_id) {
    int site_index = findSite(site_id);
    if (site_index < 0) {
        std::cout << "ERR SITE\n";
        return;
    }
    const Site &site = SITES[site_index];
    int cost = site.depth / 10 + site.hazard;
    if (state.oxygen < cost) {
        std::cout << "ERR OXYGEN\n";
        return;
    }
    pushHistory(state);
    state.oxygen -= cost;
    state.current = site_index;
    state.visits[site_index] += 1;
    state.dives += 1;
    state.ops += 1;
    std::cout << "OK DIVE " << site.id
              << " oxygen=" << state.oxygen << "\n";
}

void scanCommand(State &state) {
    if (state.current < 0) {
        std::cout << "ERR NO_SITE\n";
        return;
    }
    std::string site_id = SITES[state.current].id;
    int target = -1;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (TREASURES[index].site == site_id) {
            if (!state.revealed[index] && !state.collected[index]) {
                target = index;
                break;
            }
        }
    }
    if (target < 0) {
        std::cout << "ERR EXHAUSTED\n";
        return;
    }
    int cost = 2 + SITES[state.current].hazard;
    if (state.oxygen < cost) {
        std::cout << "ERR OXYGEN\n";
        return;
    }
    pushHistory(state);
    state.oxygen -= cost;
    state.revealed[target] = 1;
    state.scans += 1;
    state.ops += 1;
    std::cout << "OK SCAN " << TREASURES[target].id
              << " oxygen=" << state.oxygen << "\n";
}

void collectCommand(State &state, const std::string &treasure_id) {
    if (state.current < 0) {
        std::cout << "ERR NO_SITE\n";
        return;
    }
    int index = findTreasure(treasure_id);
    if (index < 0) {
        std::cout << "ERR ID\n";
        return;
    }
    const Treasure &item = TREASURES[index];
    std::string site_id = SITES[state.current].id;
    if (item.site != site_id) {
        std::cout << "ERR SITE\n";
        return;
    }
    if (state.collected[index]) {
        std::cout << "ERR COLLECTED\n";
        return;
    }
    if (!state.revealed[index]) {
        std::cout << "ERR HIDDEN\n";
        return;
    }
    int cost = (item.weight + 1) / 2;
    if (state.oxygen < cost) {
        std::cout << "ERR OXYGEN\n";
        return;
    }
    int used = usedWeight(state);
    if (used + item.weight > state.capacity) {
        std::cout << "ERR CAPACITY\n";
        return;
    }
    pushHistory(state);
    state.oxygen -= cost;
    state.collected[index] = 1;
    state.score += item.value;
    state.ops += 1;
    std::cout << "OK COLLECT " << item.id
              << " value=" << item.value
              << " oxygen=" << state.oxygen
              << " used=" << usedWeight(state) << "\n";
}
