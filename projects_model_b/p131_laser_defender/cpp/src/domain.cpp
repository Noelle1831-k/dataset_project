#include "../src/common.hpp"
using namespace std;
using namespace engine;

Enemy engine::clone_enemy(const Enemy &source) {
 Enemy copy = source;
 return copy;
}

Enemy engine::make_enemy(const string &ident, int hp, int armor, int lane, int speed) {
 Enemy enemy; enemy.ident = ident; enemy.hp = enemy.max_hp = hp; enemy.armor = armor;
 enemy.lane = lane; enemy.speed = speed; enemy.distance = 12 + lane; return enemy;
}

State engine::reset_state(const string &sector, int difficulty) {
 State state; state.sector = sector; state.difficulty = difficulty; state.initialized = true; return state;
}

State engine::clone_state(const State &source) {
 State copy = source; copy.enemies.clear();
 for (const Enemy &enemy : source.enemies) copy.enemies.push_back(clone_enemy(enemy));
 return copy;
}

bool engine::has_ident(const vector<Enemy> &enemies, const string &ident) {
 for (const Enemy &enemy : enemies) if (enemy.ident == ident) return true;
 return false;
}

bool engine::active(const State &state) { return state.initialized && !state.game_over; }
