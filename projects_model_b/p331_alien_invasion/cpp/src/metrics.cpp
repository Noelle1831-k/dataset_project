#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

static Alien *met_top(vector<Alien *> active) {
  if (active.empty()) return nullptr;
  sort(active.begin(), active.end(), [](const Alien *left, const Alien *right) {
    if (left->power != right->power) return left->power > right->power;
    return left->ident < right->ident;
  });
  return active.front();
}

vector<string> met_report(const State &state) {
  vector<Alien *> active = const_cast<Registry &>(state.registry).items.empty()
    ? vector<Alien *>() : reg_active(const_cast<Registry &>(state.registry));
  vector<i64> values;
  for (Alien *alien : active) values.push_back(alien->power);
  sort(values.begin(), values.end());
  size_t count = values.size();
  i64 total = 0;
  for (i64 value : values) total += value;
  i64 mean_bp = count ? (total * 10000) / static_cast<i64>(count) : 0;
  i64 median = 0, p90 = 0;
  if (count) {
    size_t middle = count / 2;
    median = count % 2 ? values[middle] : (values[middle - 1] + values[middle]) / 2;
    p90 = values[((count - 1) * 90) / 100];
  }
  size_t total_items = state.registry.items.size();
  int down = static_cast<int>(total_items) - static_cast<int>(count);
  Alien *top = met_top(active);
  vector<string> lines;
  lines.push_back("REPORT base=" + state.base + " difficulty=" + to_string(state.difficulty)
    + " revision=" + to_string(state.revision));
  lines.push_back("COUNTS total=" + to_string(total_items) + " active=" + to_string(count)
    + " down=" + to_string(down));
  lines.push_back("SCORE total=" + to_string(state.score));
  lines.push_back("POWER total=" + to_string(total) + " mean_bp=" + to_string(mean_bp)
    + " max=" + to_string(count ? values.back() : 0) + " median=" + to_string(median)
    + " p90=" + to_string(p90));
  lines.push_back("THREAT=" + dom_threat(total));
  string sectors = "";
  for (const auto &entry : reg_sector_counts(const_cast<Registry &>(state.registry))) {
    if (!sectors.empty()) sectors += " ";
    sectors += string(1, entry.first) + "=" + to_string(entry.second);
  }
  lines.push_back("SECTOR " + (sectors.empty() ? "none" : sectors));
  lines.push_back(top ? "TOP id=" + to_string(top->ident) + " power=" + to_string(top->power)
    + " type=" + top->kind : "TOP none");
  return lines;
}

}
