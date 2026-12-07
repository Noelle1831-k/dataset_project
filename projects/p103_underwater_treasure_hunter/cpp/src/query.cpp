#include "app.hpp"

#include <iostream>

namespace {
int revealedCount(const State &state, int site_index) {
    int total = 0;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (TREASURES[index].site == SITES[site_index].id && state.revealed[index]) {
            total += 1;
        }
    }
    return total;
}

void printSite(const State &state, int index) {
    const Site &site = SITES[index];
    std::cout << "SITE " << site.id
              << " depth=" << site.depth
              << " hazard=" << site.hazard
              << " state=" << siteStateName(state, index)
              << " revealed=" << revealedCount(state, index)
              << " available=" << availableCount(state, index)
              << " visits=" << state.visits[index] << "\n";
}

void statusView(const State &state) {
    std::string site_id = state.current < 0 ? "NONE" : SITES[state.current].id;
    std::cout << "STATUS site=" << site_id
              << " oxygen=" << state.oxygen
              << " capacity=" << state.capacity
              << " used=" << usedWeight(state)
              << " score=" << state.score
              << " actions=" << state.ops
              << " undos=" << state.undos
              << " dives=" << state.dives
              << " scans=" << state.scans << "\n";
}

void inventoryView(const State &state) {
    int count = 0;
    int value_sum = 0;
    int weight_sum = 0;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (state.collected[index]) {
            count += 1;
            value_sum += TREASURES[index].value;
            weight_sum += TREASURES[index].weight;
        }
    }
    std::cout << "INVENTORY count=" << count
              << " value=" << value_sum
              << " weight=" << weight_sum << "\n";
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (state.collected[index]) {
            const Treasure &item = TREASURES[index];
            std::cout << "ITEM " << item.id
                      << " value=" << item.value
                      << " weight=" << item.weight << "\n";
        }
    }
}
}

void queryCommand(State &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        std::cout << "ERR ARG\n";
        return;
    }
    const std::string &kind = args[0];
    if (kind == "STATUS" && args.size() == 1) {
        statusView(state);
        return;
    }
    if (kind == "SITES" && args.size() == 1) {
        std::cout << "SITES count=" << SITE_COUNT << "\n";
        for (int index = 0; index < SITE_COUNT; index += 1) {
            printSite(state, index);
        }
        return;
    }
    if (kind == "SITE" && args.size() == 2) {
        int index = findSite(args[1]);
        if (index < 0) {
            std::cout << "ERR SITE\n";
            return;
        }
        printSite(state, index);
        return;
    }
    if (kind == "TREASURE" && args.size() == 2) {
        int index = findTreasure(args[1]);
        if (index < 0) {
            std::cout << "ERR ID\n";
            return;
        }
        const Treasure &item = TREASURES[index];
        std::cout << "TREASURE " << item.id
                  << " site=" << item.site
                  << " value=" << item.value
                  << " weight=" << item.weight
                  << " status=" << treasureStateName(state, index) << "\n";
        return;
    }
    if (kind == "INVENTORY" && args.size() == 1) {
        inventoryView(state);
        return;
    }
    std::cout << "ERR ARG\n";
}
