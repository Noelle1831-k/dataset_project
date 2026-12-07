#include "../src/common.hpp"
using namespace std;
using namespace engine;

static int accuracy_bp(const State &state) { return state.shots ? state.hits * 10000 / state.shots : 0; }

string engine::format_state(const State &state) {
 return "STATE sector=" + state.sector + " difficulty=" + to_string(state.difficulty) + " tick=" + to_string(state.tick) +
  " hull=" + to_string(state.hull) + " barrier=" + to_string(state.barrier) + " charges=" + to_string(state.charges) +
  " laser=" + to_string(state.laser) + " shield=" + to_string(state.shield_level) + " score=" + to_string(state.score) +
  " enemies=" + to_string(state.enemies.size()) + " game=" + (state.game_over ? "DOWN" : "ACTIVE");
}

string engine::format_score(const State &state) {
 return "SCORE points=" + to_string(state.score) + " kills=" + to_string(state.kills) + " breaches=" + to_string(state.breaches) +
  " shots=" + to_string(state.shots) + " hits=" + to_string(state.hits) + " accuracy_bp=" + to_string(accuracy_bp(state));
}

string engine::format_stats(State &state) {
 vector<int> values; int pressure = 0, fragile = 0;
 for (const Enemy &enemy : state.enemies) { values.push_back(enemy.hp); pressure += enemy.speed; fragile += is_fragile(enemy) ? 1 : 0; }
 int total = 0; for (int value : values) total += value;
 vector<Enemy *> leaders = top_threat(state, 1); Enemy *top = leaders.empty() ? nullptr : leaders.front();
 return "STATS enemies=" + to_string(values.size()) + " avg_hp=" + to_string(values.empty() ? 0 : total / static_cast<int>(values.size())) +
  " median_hp=" + to_string(median(values)) + " min_hp=" + to_string(values.empty() ? 0 : *min_element(values.begin(), values.end())) +
  " max_hp=" + to_string(values.empty() ? 0 : *max_element(values.begin(), values.end())) + " pressure=" + to_string(pressure) +
  " fragile=" + to_string(fragile) + " accuracy_bp=" + to_string(accuracy_bp(state)) + " top=" + (top ? top->ident : "-") +
  " top_speed=" + to_string(top ? top->speed : 0);
}

vector<string> engine::format_lanes(const vector<LaneRow> &rows) {
 vector<string> lines;
 for (const LaneRow &row : rows) {
  lines.push_back("LANE lane=" + to_string(row.lane) + " enemies=" + to_string(row.count) +
   " nearest=" + to_string(row.nearest) + " pressure=" + to_string(row.pressure));
 }
 return lines;
}
