#include "../src/common.hpp"
using namespace std;
using namespace engine;

Enemy *Registry::get(const string &ident) {
 for (Enemy &enemy : state.enemies) if (enemy.ident == ident) return &enemy;
 return nullptr;
}

Status Registry::add(const Enemy &enemy, string &error) {
 if (get(enemy.ident)) { error = "ERR EXISTS id=" + enemy.ident; return Status::Exists; }
 if (state.enemies.size() >= 64) { error = "ERR LIMIT arena full"; return Status::Limit; }
 state.enemies.push_back(enemy); ++state.total_spawned; return Status::Ok;
}

bool Registry::remove(const string &ident, Enemy &removed) {
 for (auto it = state.enemies.begin(); it != state.enemies.end(); ++it) if (it->ident == ident) {
  removed = *it; state.enemies.erase(it); ++state.total_removed; return true;
 }
 return false;
}

vector<Enemy *> Registry::ordered() {
 vector<Enemy *> rows; for (Enemy &enemy : state.enemies) rows.push_back(&enemy);
 sort(rows.begin(), rows.end(), [](const Enemy *left, const Enemy *right) {
  if (left->distance != right->distance) return left->distance < right->distance;
  return left->ident < right->ident;
 });
 return rows;
}

vector<LaneRow> Registry::lane_rows() {
 vector<LaneRow> rows;
 for (int lane = 0; lane < 8; ++lane) {
  LaneRow row; row.lane = lane;
  for (const Enemy &enemy : state.enemies) if (enemy.lane == lane) {
   ++row.count; row.nearest = row.nearest < 0 ? enemy.distance : min(row.nearest, enemy.distance); row.pressure += enemy.speed;
  }
  rows.push_back(row);
 }
 return rows;
}
