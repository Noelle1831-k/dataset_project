#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::reg {
void add(unordered_map<string, Strategy> &items, const Strategy &strategy) {
  items[strategy.ident] = strategy;
}

Strategy *find(unordered_map<string, Strategy> &items, const string &ident) {
  auto it = items.find(ident);
  return it == items.end() ? nullptr : &it->second;
}

const Strategy *find(const unordered_map<string, Strategy> &items, const string &ident) {
  auto it = items.find(ident);
  return it == items.end() ? nullptr : &it->second;
}

vector<Strategy> values(const unordered_map<string, Strategy> &items) {
  vector<Strategy> result;
  for (const auto &entry : items) result.push_back(entry.second);
  return result;
}

i64 totalMoves(const unordered_map<string, Strategy> &items) {
  i64 total = 0;
  for (const auto &entry : items) total += entry.second.moves;
  return total;
}

i64 totalScore(const unordered_map<string, Strategy> &items) {
  i64 total = 0;
  for (const auto &entry : items) total += entry.second.score;
  return total;
}
}
