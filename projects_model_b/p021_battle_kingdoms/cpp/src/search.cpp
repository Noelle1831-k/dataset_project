#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

i64 engine::metric_value(const Kingdom &kingdom, const string &key) {
  if (key == "POWER") return kingdom.power();
  if (key == "TROOPS") return kingdom.total_troops();
  if (key == "WALLS") return kingdom.walls;
  if (key == "RAIDS") return kingdom.raids_won;
  if (key == "GOLD") return kingdom.gold;
  if (key == "WOOD") return kingdom.wood;
  return kingdom.stone;
}

bool engine::matches(i64 value, const string &op, i64 target) {
  if (op == "LT") return value < target;
  if (op == "LE") return value <= target;
  if (op == "EQ") return value == target;
  if (op == "GE") return value >= target;
  return value > target;
}

vector<string> engine::filter_lines(const vector<Kingdom> &kingdoms, const vector<string> &tokens) {
  require_args(tokens, 3);
  static const char *const keys[7] = {"POWER", "GOLD", "WOOD", "STONE", "TROOPS", "WALLS", "RAIDS"};
  static const char *const ops[5] = {"LT", "LE", "EQ", "GE", "GT"};
  string key = parse_choice(tokens[0], keys, 7, "KEY");
  string op = parse_choice(tokens[1], ops, 5, "OP");
  i64 target = parse_int(tokens[2], 0, 999999);
  struct Row { const Kingdom *kingdom; i64 value; };
  vector<Row> rows;
  for (const Kingdom &kingdom : kingdoms) {
    i64 value = metric_value(kingdom, key);
    if (matches(value, op, target)) rows.push_back(Row{&kingdom, value});
  }
  sort(rows.begin(), rows.end(), [](const Row &left, const Row &right) {
    if (left.value != right.value) return left.value > right.value;
    return left.kingdom->name < right.kingdom->name;
  });
  vector<string> lines;
  for (const Row &row : rows) {
    lines.push_back("ROW " + row.kingdom->name + " " + key + "=" + to_string(row.value));
  }
  lines.push_back("END FILTER count=" + to_string(rows.size()) + " key=" + key + " op=" + op +
                  " value=" + to_string(target));
  return lines;
}

vector<string> engine::leaderboard_lines(const vector<Kingdom> &kingdoms, i64 limit) {
  if (limit < 1 || limit > MAX_RANK) throw ArgError("RANGE");
  vector<const Kingdom *> ranked;
  for (const Kingdom &kingdom : kingdoms) ranked.push_back(&kingdom);
  sort(ranked.begin(), ranked.end(), [](const Kingdom *left, const Kingdom *right) {
    if (left->power() != right->power()) return left->power() > right->power();
    return left->name < right->name;
  });
  vector<string> lines;
  for (size_t index = 0; index < ranked.size() && static_cast<i64>(index) < limit; ++index) {
    const Kingdom *kingdom = ranked[index];
    lines.push_back("RANK " + to_string(index + 1) + " " + kingdom->name + " power=" +
                    to_string(kingdom->power()) + " troops=" + to_string(kingdom->total_troops()));
  }
  lines.push_back("END LEADERBOARD count=" + to_string(lines.size()));
  return lines;
}
