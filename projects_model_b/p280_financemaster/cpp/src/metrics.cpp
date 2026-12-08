#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

size_t met_rank_index(size_t count, size_t numerator, size_t denominator) {
  if (count == 0) {
    return 0;
  }
  const size_t index = (numerator * count + denominator - 1) / denominator;
  return index == 0 ? 0 : index - 1;
}

StatsPacket met_compute(const Registry &registry) {
  StatsPacket packet;
  vector<i64> values;
  for (const Action &action : registry.items()) {
    if (!action.voided) {
      values.push_back(action.amount);
    }
  }
  sort(values.begin(), values.end());
  packet.count = static_cast<i64>(values.size());
  if (values.empty()) {
    return packet;
  }
  i64 total = 0;
  for (i64 value : values) {
    total += value;
  }
  packet.sum = total;
  packet.mean = total / packet.count;
  const size_t middle = values.size() / 2;
  if (values.size() % 2 == 1) {
    packet.median = values[middle];
  } else {
    packet.median = (values[middle - 1] + values[middle]) / 2;
  }
  packet.p90 = values[met_rank_index(values.size(), 9, 10)];
  packet.max = values.back();
  packet.min = values.front();
  i64 outliers = 0;
  for (i64 value : values) {
    if (value > 2 * packet.median) {
      outliers += 1;
    }
  }
  packet.outliers = outliers;
  return packet;
}

string fmt_err(const string &code) {
  return "ERR " + code;
}

string fmt_init(const Company &company) {
  return "OK cash=" + to_string(company.cash) + " revenue=" +
         to_string(company.revenue) + " opex=" + to_string(company.opex) +
         " turn=" + to_string(company.turn);
}

string fmt_act(const Engine &engine) {
  const Company &company = engine.company();
  return "OK action=" + to_string(engine.last_action_id()) + " turn=" +
         to_string(company.turn) + " cash=" + to_string(company.cash) +
         " score=" + to_string(dom_score(company));
}

string fmt_step(const Company &company) {
  return "OK turn=" + to_string(company.turn) + " cash=" +
         to_string(company.cash) + " revenue=" +
         to_string(dom_revenue_rate(company)) + " opex=" +
         to_string(company.opex) + " profit=" +
         to_string(dom_profit_rate(company));
}

string fmt_undo(const Engine &engine) {
  const Company &company = engine.company();
  return "OK reverted=" + to_string(engine.last_reverted()) + " turn=" +
         to_string(company.turn) + " cash=" + to_string(company.cash) +
         " actions=" + to_string(engine.registry().active_count());
}

vector<string> fmt_report(const Engine &engine) {
  const Company &company = engine.company();
  const vector<string> &alerts = engine.alerts();
  string flags;
  for (size_t index = 0; index < alerts.size(); index += 1) {
    flags += index == 0 ? alerts[index] : "," + alerts[index];
  }
  if (flags.empty()) {
    flags = "NONE";
  }
  vector<string> lines;
  lines.push_back("REPORT score=" + to_string(dom_score(company)) + " profit=" +
                  to_string(dom_profit_rate(company)) + " margin_bp=" +
                  to_string(dom_margin_bp(company)) + " verdict=" +
                  dom_verdict(company));
  lines.push_back("STATE cash=" + to_string(company.cash) + " revenue=" +
                  to_string(company.revenue) + " opex=" + to_string(company.opex) +
                  " price_bp=" + to_string(company.price_bp) + " staff=" +
                  to_string(company.staff) + " market_bp=" +
                  to_string(company.market_bp) + " turn=" + to_string(company.turn) +
                  " actions=" + to_string(engine.registry().active_count()) +
                  " status=" + dom_status_label(company));
  lines.push_back("ALERT count=" + to_string(alerts.size()) + " flags=" + flags);
  return lines;
}

string fmt_stats(const StatsPacket &packet) {
  return "STATS count=" + to_string(packet.count) + " sum=" + to_string(packet.sum) +
         " mean=" + to_string(packet.mean) + " median=" + to_string(packet.median) +
         " p90=" + to_string(packet.p90) + " max=" + to_string(packet.max) +
         " min=" + to_string(packet.min) + " outliers=" + to_string(packet.outliers);
}

vector<string> fmt_query(const vector<const Action *> &rows, size_t count) {
  vector<string> lines;
  for (const Action *action : rows) {
    lines.push_back(string("ROW id=") + to_string(action->id) + " kind=" +
                    dom_kind_name(action->kind) + " amount=" +
                    to_string(action->amount) + " turn=" + to_string(action->turn) +
                    " status=" + (action->voided ? "VOID" : "OK"));
  }
  lines.push_back("END count=" + to_string(count));
  return lines;
}

}  // namespace engine
