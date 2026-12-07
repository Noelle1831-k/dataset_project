#include "app.hpp"

using namespace std;

void initWorld(World &world) {
    world.inited = false;
    world.capacity = 0;
    world.roster.clear();
    world.totalReward = 0;
    world.totalDamage = 0;
    world.tracks = 0;
    world.hunted = 0;
    world.escaped = 0;
    world.undos = 0;
    world.history.clear();
}

void resetWorld(World &world, int capacity) {
    initWorld(world);
    world.inited = true;
    world.capacity = capacity;
}

Monster *findMonster(World &world, int monsterId) {
    for (size_t i = 0; i < world.roster.size(); i++) {
        if (world.roster[i].id == monsterId) {
            return &world.roster[i];
        }
    }
    return NULL;
}

bool removeMonster(World &world, int monsterId) {
    for (size_t i = 0; i < world.roster.size(); i++) {
        if (world.roster[i].id == monsterId) {
            world.roster.erase(world.roster.begin() + static_cast<int>(i));
            return true;
        }
    }
    return false;
}

int activeCount(const World &world) {
    int count = 0;
    for (size_t i = 0; i < world.roster.size(); i++) {
        if (world.roster[i].status == STATUS_ACTIVE) {
            count += 1;
        }
    }
    return count;
}

long long activeHpTotal(const World &world) {
    long long total = 0;
    for (size_t i = 0; i < world.roster.size(); i++) {
        if (world.roster[i].status == STATUS_ACTIVE) {
            total += world.roster[i].hp;
        }
    }
    return total;
}

int maxActiveThreat(const World &world) {
    int best = 0;
    for (size_t i = 0; i < world.roster.size(); i++) {
        if (world.roster[i].status == STATUS_ACTIVE && world.roster[i].threat > best) {
            best = world.roster[i].threat;
        }
    }
    return best;
}
