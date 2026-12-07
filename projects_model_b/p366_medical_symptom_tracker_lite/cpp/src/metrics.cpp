#include "common.hpp"

using namespace std;

namespace engine {

i64 percentile90(const vector<i64>& values) {
  if (values.empty()) {
    throw ProtocolError("EMPTY");
  }
  i64 count = static_cast<i64>(values.size());
  i64 index = (90 * count + 99) / 100 - 1;
  if (index < 0) {
    index = 0;
  }
  return values[static_cast<size_t>(index)];
}

i64 medianValue(const vector<i64>& values) {
  vector<i64> ordered = values;
  sort(ordered.begin(), ordered.end());
  size_t count = ordered.size();
  if (count % 2 == 1) {
    return ordered[count / 2];
  }
  return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

Rollup computeRollup(const vector<Entry>& entries) {
  Rollup stats;
  if (entries.empty()) {
    return stats;
  }
  i64 totalSev = 0;
  i64 maxSev = 0;
  i64 totalDur = 0;
  vector<i64> durations;
  for (const Entry& entry : entries) {
    totalSev += entry.severity;
    totalDur += entry.duration;
    durations.push_back(entry.duration);
    if (entry.severity > maxSev) {
      maxSev = entry.severity;
    }
  }
  stats.valid = true;
  stats.count = static_cast<i64>(entries.size());
  stats.avgBp = totalSev * 1000 / stats.count;
  stats.maxSev = maxSev;
  stats.totalDur = totalDur;
  stats.medDur = medianValue(durations);
  vector<i64> sorted = durations;
  sort(sorted.begin(), sorted.end());
  stats.p90Dur = percentile90(sorted);
  return stats;
}

ReportScope parseReport(const Fields& fields) {
  requireKeys(fields, {}, {"patient", "symptom"});
  bool hasPatient = fields.count("patient") > 0;
  bool hasSymptom = fields.count("symptom") > 0;
  if (hasPatient == hasSymptom) {
    throw ProtocolError("SYNTAX");
  }
  ReportScope scope;
  if (hasPatient) {
    scope.key = "patient";
    scope.value = decodeName(fields.at("patient"));
  } else {
    scope.key = "symptom";
    scope.value = decodeName(fields.at("symptom"));
  }
  return scope;
}

string renderReport(const ReportScope& scope, const Rollup& stats) {
  if (!stats.valid) {
    return "ERR EMPTY";
  }
  char buffer[256];
  snprintf(buffer, sizeof(buffer),
           "REPORT %s=%s count=%lld avg_sev_bp=%lld max_sev=%lld "
           "total_dur=%lld med_dur=%lld p90_dur=%lld",
           scope.key.c_str(), scope.value.c_str(),
           static_cast<long long>(stats.count),
           static_cast<long long>(stats.avgBp),
           static_cast<long long>(stats.maxSev),
           static_cast<long long>(stats.totalDur),
           static_cast<long long>(stats.medDur),
           static_cast<long long>(stats.p90Dur));
  return string(buffer);
}

string severityBand(i64 avgBp) {
  if (avgBp >= 8000) {
    return "critical";
  }
  if (avgBp >= 6000) {
    return "elevated";
  }
  if (avgBp >= 4000) {
    return "moderate";
  }
  return "low";
}

i64 clampSeverity(i64 value) {
  if (value < SEV_MIN) {
    return SEV_MIN;
  }
  if (value > SEV_MAX) {
    return SEV_MAX;
  }
  return value;
}

}  // namespace engine
