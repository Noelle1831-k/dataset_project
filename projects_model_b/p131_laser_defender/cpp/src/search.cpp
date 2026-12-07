#include "../src/common.hpp"
using namespace std;
using namespace engine;

bool engine::is_fragile(const Enemy &enemy) { return enemy.hp <= 10; }

Enemy *engine::nearest(State &state) {
 vector<Enemy *> rows; for (Enemy &enemy : state.enemies) rows.push_back(&enemy);
 sort(rows.begin(), rows.end(), [](const Enemy *a, const Enemy *b) {
  return a->distance != b->distance ? a->distance < b->distance : a->ident < b->ident; });
 return rows.empty() ? nullptr : rows.front();
}

vector<Enemy *> engine::top_threat(State &state, int limit) {
 vector<Enemy *> rows; for (Enemy &enemy : state.enemies) rows.push_back(&enemy);
 sort(rows.begin(), rows.end(), [](const Enemy *a, const Enemy *b) {
  return a->speed != b->speed ? a->speed > b->speed : a->ident < b->ident; });
 if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
 return rows;
}

int engine::median(vector<int> values) {
 if (values.empty()) return 0; sort(values.begin(), values.end()); size_t middle = values.size() / 2;
 return values.size() % 2 ? values[middle] : (values[middle - 1] + values[middle]) / 2;
}
