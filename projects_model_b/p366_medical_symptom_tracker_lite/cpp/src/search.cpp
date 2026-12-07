#include "common.hpp"

using namespace std;

namespace engine {

Criteria parseFilter(const Fields& fields) {
  requireKeys(fields, {}, {"patient", "symptom", "min_sev", "max_sev"});
  Criteria criteria;
  if (fields.count("patient") > 0) {
    criteria.hasPatient = true;
    criteria.patient = decodeName(fields.at("patient"));
  }
  if (fields.count("symptom") > 0) {
    criteria.hasSymptom = true;
    criteria.symptom = decodeName(fields.at("symptom"));
  }
  if (fields.count("min_sev") > 0) {
    criteria.minSev = decodeInt(fields.at("min_sev"), SEV_MIN, SEV_MAX);
  }
  if (fields.count("max_sev") > 0) {
    criteria.maxSev = decodeInt(fields.at("max_sev"), SEV_MIN, SEV_MAX);
  }
  if (criteria.minSev > criteria.maxSev) {
    throw ProtocolError("BAD_ARG");
  }
  return criteria;
}

bool matchEntry(const Entry& entry, const Criteria& criteria) {
  if (criteria.hasPatient && entry.patient != criteria.patient) {
    return false;
  }
  if (criteria.hasSymptom && entry.symptom != criteria.symptom) {
    return false;
  }
  if (entry.severity < criteria.minSev) {
    return false;
  }
  if (entry.severity > criteria.maxSev) {
    return false;
  }
  return true;
}

vector<Entry> filterEntries(const Registry& registry, const Criteria& criteria) {
  vector<Entry> matched;
  for (const Entry& entry : registry.allEntries()) {
    if (matchEntry(entry, criteria)) {
      matched.push_back(entry);
    }
  }
  sort(matched.begin(), matched.end(),
       [](const Entry& left, const Entry& right) {
         if (left.severity != right.severity) {
           return left.severity > right.severity;
         }
         if (left.duration != right.duration) {
           return left.duration > right.duration;
         }
         return left.sid < right.sid;
       });
  return matched;
}

vector<string> renderFilter(const vector<Entry>& entries) {
  vector<string> lines;
  lines.push_back("FILTER " + to_string(entries.size()));
  for (const Entry& entry : entries) {
    lines.push_back(renderEntry(entry));
  }
  return lines;
}

RankOptions parseLeaderboard(const Fields& fields) {
  requireKeys(fields, {}, {"symptom", "k"});
  RankOptions options;
  if (fields.count("symptom") > 0) {
    options.hasSymptom = true;
    options.symptom = decodeName(fields.at("symptom"));
  }
  if (fields.count("k") > 0) {
    options.rank = decodeInt(fields.at("k"), 1, MAX_RANK);
  }
  return options;
}

vector<RankRow> leaderboard(const Registry& registry, const RankOptions& options) {
  map<string, pair<i64, i64>> totals;
  for (const Entry& entry : registry.allEntries()) {
    if (options.hasSymptom && entry.symptom != options.symptom) {
      continue;
    }
    auto slot = totals.find(entry.patient);
    if (slot == totals.end()) {
      totals[entry.patient] = make_pair(entry.severity, static_cast<i64>(1));
    } else {
      slot->second.first += entry.severity;
      slot->second.second += 1;
    }
  }
  vector<RankRow> rows;
  for (const auto& pair : totals) {
    RankRow row;
    row.patient = pair.first;
    row.avgBp = pair.second.first * 1000 / pair.second.second;
    row.count = pair.second.second;
    rows.push_back(row);
  }
  sort(rows.begin(), rows.end(),
       [](const RankRow& left, const RankRow& right) {
         if (left.avgBp != right.avgBp) {
           return left.avgBp > right.avgBp;
         }
         if (left.count != right.count) {
           return left.count > right.count;
         }
         return left.patient < right.patient;
       });
  if (static_cast<i64>(rows.size()) > options.rank) {
    rows.resize(static_cast<size_t>(options.rank));
  }
  return rows;
}

vector<string> renderLeaderboard(const vector<RankRow>& rows) {
  vector<string> lines;
  lines.push_back("LEADERBOARD " + to_string(rows.size()));
  for (size_t index = 0; index < rows.size(); index += 1) {
    const RankRow& row = rows[index];
    lines.push_back("RANK " + to_string(index + 1) + " " + row.patient + " "
                    + to_string(row.avgBp) + " " + to_string(row.count));
  }
  return lines;
}

}  // namespace engine
