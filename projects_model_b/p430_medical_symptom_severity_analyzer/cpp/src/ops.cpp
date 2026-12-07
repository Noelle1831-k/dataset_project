#include "common.hpp"
using namespace std;
using namespace engine;
vector<string> Operations::log(const vector<string>& args) {
  if (args.size() != 4) return {"ERR SYNTAX"};
  string rid, symptom; i64 severity = 0, day = 0;
  if (!parse_id(args[0], rid) || !parse_word(args[1], symptom) ||
      !parse_int(args[2], MIN_SEVERITY, MAX_SEVERITY, severity) ||
      !parse_int(args[3], DAY_MIN, DAY_MAX, day)) return {"ERR ARG"};
  if (registry.has(rid)) return {"ERR DUP"};
  Record record; record.rid = rid; record.symptom = symptom; record.severity = severity; record.day = day;
  registry.add(record);
  journal.record("LOG", rid, nullptr);
  return {"OK LOG id=" + rid + " count=" + to_string(registry.count())};
}
vector<string> Operations::update(const vector<string>& args) {
  if (args.size() != 2) return {"ERR SYNTAX"};
  string rid; i64 severity = 0;
  if (!parse_id(args[0], rid) || !parse_int(args[1], MIN_SEVERITY, MAX_SEVERITY, severity)) return {"ERR ARG"};
  auto found = registry.rows.find(rid);
  if (found == registry.rows.end()) return {"ERR NOT_FOUND"};
  journal.record("UPDATE", rid, &found->second);
  adjust_severity(found->second, severity);
  return {"OK UPDATE id=" + rid + " severity=" + to_string(severity) +
          " revisions=" + to_string(found->second.revisions)};
}
vector<string> Operations::remove(const vector<string>& args) {
  if (args.size() != 1) return {"ERR SYNTAX"};
  string rid; if (!parse_id(args[0], rid)) return {"ERR ARG"};
  auto found = registry.rows.find(rid);
  if (found == registry.rows.end()) return {"ERR NOT_FOUND"};
  journal.record("REMOVE", rid, &found->second);
  registry.remove(rid);
  return {"OK REMOVE id=" + rid + " count=" + to_string(registry.count())};
}
vector<string> Operations::inspect(const vector<string>& args) {
  if (args.size() != 1) return {"ERR SYNTAX"};
  string rid; if (!parse_id(args[0], rid)) return {"ERR ARG"};
  const Record* record = registry.get(rid);
  if (record == nullptr) return {"ERR NOT_FOUND"};
  return {"OK INSPECT id=" + record->rid + " symptom=" + record->symptom +
          " severity=" + to_string(record->severity) + " day=" + to_string(record->day) +
          " revisions=" + to_string(record->revisions)};
}
vector<string> Operations::rollback(const vector<string>& args) {
  if (args.size() != 1) return {"ERR SYNTAX"};
  i64 steps = 0; if (!parse_int(args[0], 1, 100, steps)) return {"ERR ARG"};
  i64 undone = journal.undo(registry, steps);
  return {"OK ROLLBACK undone=" + to_string(undone) + " count=" + to_string(registry.count())};
}
