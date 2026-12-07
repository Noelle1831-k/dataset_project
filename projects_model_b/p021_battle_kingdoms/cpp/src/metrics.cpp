#include "common.hpp"
#include <sstream>

using namespace std;
using namespace engine;

i64 engine::median_of(vector<i64> values) {
  if (values.empty()) return 0;
  sort(values.begin(), values.end());
  size_t middle = values.size() / 2;
  if (values.size() % 2 == 1) return values[middle];
  return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::percentile_of(vector<i64> values, int percent) {
  if (values.empty()) return 0;
  sort(values.begin(), values.end());
  size_t index = (values.size() - 1) * static_cast<size_t>(percent) / 100;
  return values[index];
}

pair<i64, i64> engine::spread_of(vector<i64> values) {
  if (values.empty()) return {0, 0};
  sort(values.begin(), values.end());
  return {values.back(), values.back() - values.front()};
}

string engine::format_state(const Kingdom &kingdom) {
  ostringstream out;
  out << "STATE " << kingdom.name << " status=" << kingdom.status
      << " gold=" << kingdom.gold << " wood=" << kingdom.wood << " stone=" << kingdom.stone
      << " farms=" << kingdom.farms << " mines=" << kingdom.mines
      << " barracks=" << kingdom.barracks << " walls=" << kingdom.walls
      << " spear=" << kingdom.spear << " archer=" << kingdom.archer
      << " knight=" << kingdom.knight << " troops=" << kingdom.total_troops()
      << " power=" << kingdom.power() << " raids_won=" << kingdom.raids_won
      << " raids_lost=" << kingdom.raids_lost;
  return out.str();
}

string engine::format_summary(const Registry &registry, const JournalLog &journal) {
  Totals totals = registry.tally();
  vector<Kingdom> kingdoms = registry.all();
  vector<i64> powers;
  for (const Kingdom &kingdom : kingdoms) powers.push_back(kingdom.power());
  i64 count = totals.kingdoms;
  i64 mean_power = count == 0 ? 0 : totals.power / count;
  pair<i64, i64> span = spread_of(powers);
  ostringstream out;
  out << "SUMMARY kingdoms=" << count << " active=" << totals.active << " fallen=" << totals.fallen
      << " gold=" << totals.gold << " wood=" << totals.wood << " stone=" << totals.stone
      << " troops=" << totals.troops << " power=" << totals.power
      << " mean_power=" << mean_power << " median_power=" << median_of(powers)
      << " p90_power=" << percentile_of(powers, 90) << " max_power=" << span.first
      << " spread=" << span.second << " journal=" << journal.depth();
  return out.str();
}
