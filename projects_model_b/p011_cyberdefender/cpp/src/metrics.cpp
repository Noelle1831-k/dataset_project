#include "common.hpp"

using namespace std;
using namespace engine;

ReportStats engine::computeReport(const vector<Threat>& records) {
  ReportStats stats;
  stats.total = static_cast<i64>(records.size());
  if (records.empty()) {
    return stats;
  }
  vector<i64> risks;
  risks.reserve(records.size());
  i64 total_risk = 0;
  for (const Threat& item : records) {
    i64 risk = riskOf(item);
    risks.push_back(risk);
    total_risk += risk;
    if (item.status == "OPEN") {
      stats.open += 1;
    } else if (item.status == "MITIGATED") {
      stats.mitigated += 1;
    } else {
      stats.ignored += 1;
    }
    if (item.status == "OPEN" && item.severity >= 4 && item.confidence >= 8500) {
      stats.critical += 1;
    }
  }
  sort(risks.begin(), risks.end());
  i64 total = static_cast<i64>(records.size());
  i64 middle = total / 2;
  if (total % 2 == 1) {
    stats.median = risks[static_cast<size_t>(middle)];
  } else {
    stats.median = (risks[static_cast<size_t>(middle - 1)] +
                    risks[static_cast<size_t>(middle)]) / 2;
  }
  stats.mean = total_risk / total;
  stats.max_risk = risks.back();
  return stats;
}

string engine::formatRecord(const Threat& threat) {
  return "id=" + threat.id +
         " severity=" + to_string(threat.severity) +
         " confidence=" + to_string(threat.confidence) +
         " status=" + threat.status +
         " source=" + threat.source +
         " risk=" + to_string(riskOf(threat)) +
         " revision=" + to_string(threat.revision);
}

string engine::formatRank(int rank, const Threat& threat) {
  return "RANK " + to_string(rank) +
         " id=" + threat.id +
         " risk=" + to_string(riskOf(threat)) +
         " severity=" + to_string(threat.severity) +
         " confidence=" + to_string(threat.confidence);
}

string engine::formatReport(const ReportStats& stats) {
  return "OK REPORT total=" + to_string(stats.total) +
         " open=" + to_string(stats.open) +
         " mitigated=" + to_string(stats.mitigated) +
         " ignored=" + to_string(stats.ignored) +
         " critical=" + to_string(stats.critical) +
         " mean_risk=" + to_string(stats.mean) +
         " median_risk=" + to_string(stats.median) +
         " max_risk=" + to_string(stats.max_risk);
}
