#include "app.hpp"

void capture(Kingdom &kingdom, const std::string &label) {
    HistoryEntry entry;
    entry.label = label;
    entry.tick = kingdom.tick;
    entry.gold = kingdom.gold;
    entry.food = kingdom.food;
    entry.stone = kingdom.stone;
    entry.prestige = kingdom.prestige;
    entry.defense = kingdom.defense;
    entry.army = kingdom.army;
    entry.rows = kingdom.buildings;
    kingdom.history.push_back(entry);
    while (kingdom.history.size() > static_cast<std::size_t>(MAX_HISTORY)) {
        kingdom.history.erase(kingdom.history.begin());
    }
}

void dropLast(Kingdom &kingdom) {
    if (!kingdom.history.empty()) {
        kingdom.history.pop_back();
    }
}

static void restore(Kingdom &kingdom, const HistoryEntry &entry) {
    kingdom.tick = entry.tick;
    kingdom.gold = entry.gold;
    kingdom.food = entry.food;
    kingdom.stone = entry.stone;
    kingdom.prestige = entry.prestige;
    kingdom.defense = entry.defense;
    kingdom.army = entry.army;
    kingdom.buildings = entry.rows;
}

bool undo(Kingdom &kingdom, std::string &label) {
    if (kingdom.history.empty()) {
        return false;
    }
    HistoryEntry entry = kingdom.history.back();
    restore(kingdom, entry);
    kingdom.history.pop_back();
    label = entry.label;
    return true;
}
