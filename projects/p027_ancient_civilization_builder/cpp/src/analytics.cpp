#include "app.hpp"

using namespace std;

Totals totals_of(const State &st) {
  Totals total;
  total.built = static_cast<int>(st.items.size());
  total.active = 0;
  total.level_sum = 0;
  total.workers = 0;
  for (size_t i = 0; i < st.items.size(); i += 1) {
    const Item &it = st.items[i];
    if (!it.active) {
      continue;
    }
    total.active += 1;
    total.level_sum += it.level;
    total.workers += it.workers;
  }
  return total;
}

long long mean_level(const State &st) {
  Totals total = totals_of(st);
  if (total.active == 0) {
    return 0;
  }
  return total.level_sum / total.active;
}

string top_line(const State &st) {
  int score = 0;
  const Item *best = best_structure(st, score);
  if (best == NULL) {
    return "TOP -1 0";
  }
  return "TOP " + to_string(best->id) + " " + to_string(score);
}

vector<string> stats_lines(const State &st) {
  Totals total = totals_of(st);
  vector<string> lines;
  lines.push_back("TURN " + to_string(st.turn));
  lines.push_back("GOLD " + to_string(st.gold));
  lines.push_back("FOOD " + to_string(st.food));
  lines.push_back("FAITH " + to_string(st.faith));
  lines.push_back("BUILT " + to_string(total.built));
  lines.push_back("ACTIVE " + to_string(total.active));
  lines.push_back("LEVELSUM " + to_string(total.level_sum));
  lines.push_back("WORKERS " + to_string(total.workers));
  lines.push_back(top_line(st));
  lines.push_back("FAMINE " + to_string(st.famine));
  lines.push_back("END");
  return lines;
}
