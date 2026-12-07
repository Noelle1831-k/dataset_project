#include "app.hpp"

Territory::Territory() : tid(0), terrain(0), owner(NEUTRAL), troops(0), income(0), defense(0) {
}

Territory::Territory(int id, int kind, int men, int gain)
    : tid(id), terrain(kind), owner(NEUTRAL), troops(men), income(gain),
      defense(defense_bonus(kind)) {
}

Empire::Empire() : name(""), gold(20) {
}

Empire::Empire(const std::string &label) : name(label), gold(20) {
}

Game::Game() : ready(false), count(0), tick(0) {
}

void Game::reset(int size) {
    ready = true;
    count = size;
    tick = 0;
    territories.clear();
    empires.clear();
    for (int i = 0; i < size; ++i) {
        int code = (i * 13 + 5) % 100;
        int kind = 4;
        if (code < 40) {
            kind = 0;
        } else if (code < 65) {
            kind = 1;
        } else if (code < 82) {
            kind = 2;
        } else if (code < 94) {
            kind = 3;
        }
        int men = 4 + (i * 11 + 7) % 23;
        int gain = 2 + (i * 3 + 1) % 7;
        territories.push_back(Territory(i + 1, kind, men, gain));
    }
    if (size >= 2) {
        for (int i = 0; i < size; ++i) {
            std::vector<int> links;
            links.push_back((i + 1) % size);
            links.push_back((i - 1 + size) % size);
            links.push_back((i * 3 + 1) % size);
            std::sort(links.begin(), links.end());
            links.erase(std::unique(links.begin(), links.end()), links.end());
            for (std::size_t j = 0; j < links.size(); ++j) {
                if (links[j] != i) {
                    territories[i].neighbors.push_back(links[j]);
                }
            }
        }
    }
}

int Game::find_empire(const std::string &name) const {
    for (std::size_t i = 0; i < empires.size(); ++i) {
        if (empires[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Game::create_empire(const std::string &name) {
    if (static_cast<int>(empires.size()) >= MAX_EMPIRES) {
        return -1;
    }
    empires.push_back(Empire(name));
    return static_cast<int>(empires.size()) - 1;
}

int Game::owned_count(int owner) const {
    int total = 0;
    for (std::size_t i = 0; i < territories.size(); ++i) {
        if (territories[i].owner == owner) {
            total += 1;
        }
    }
    return total;
}

int Game::owned_troops(int owner) const {
    int total = 0;
    for (std::size_t i = 0; i < territories.size(); ++i) {
        if (territories[i].owner == owner) {
            total += territories[i].troops;
        }
    }
    return total;
}

int Game::owned_income(int owner) const {
    int total = 0;
    for (std::size_t i = 0; i < territories.size(); ++i) {
        if (territories[i].owner == owner) {
            total += territories[i].income;
        }
    }
    return total;
}

bool adjacent(const Game &game, int from_tid, int to_tid) {
    const Territory &source = game.territories[from_tid - 1];
    for (std::size_t i = 0; i < source.neighbors.size(); ++i) {
        if (source.neighbors[i] == to_tid - 1) {
            return true;
        }
    }
    return false;
}
