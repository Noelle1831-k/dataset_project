#include "common.hpp"

using namespace std;

namespace engine {

vector<string> handleLog(Registry& registry, Journal& journal,
                         const Fields& fields) {
  requireKeys(fields, {"id", "patient", "symptom", "severity", "duration"}, {});
  string sid = decodeId(fields.at("id"));
  string patient = decodeName(fields.at("patient"));
  string symptom = decodeName(fields.at("symptom"));
  i64 severity = decodeInt(fields.at("severity"), SEV_MIN, SEV_MAX);
  i64 duration = decodeInt(fields.at("duration"), 0, DUR_MAX);
  if (registry.has(sid)) {
    throw ProtocolError("DUP_ID");
  }
  if (registry.full()) {
    throw ProtocolError("LIMIT");
  }
  Entry entry = makeEntry(sid, patient, symptom, severity, duration);
  journal.record("ADD", sid, nullptr, -1);
  registry.add(entry);
  vector<string> lines;
  lines.push_back("OK LOG " + sid + " " + to_string(severity) + " " + to_string(duration));
  if (isHighSeverity(severity)) {
    lines.push_back("ALERT " + sid + " sev=" + to_string(severity));
  }
  return lines;
}

vector<string> handleUpdate(Registry& registry, Journal& journal,
                            const Fields& fields) {
  requireKeys(fields, {"id"}, {"severity", "duration"});
  string sid = decodeId(fields.at("id"));
  if (fields.count("severity") == 0 && fields.count("duration") == 0) {
    throw ProtocolError("SYNTAX");
  }
  const Entry* found = registry.find(sid);
  if (found == nullptr) {
    throw ProtocolError("NOT_FOUND");
  }
  Entry prior = *found;
  i64 severity = prior.severity;
  i64 duration = prior.duration;
  if (fields.count("severity") > 0) {
    severity = decodeInt(fields.at("severity"), SEV_MIN, SEV_MAX);
  }
  if (fields.count("duration") > 0) {
    duration = decodeInt(fields.at("duration"), 0, DUR_MAX);
  }
  Entry updated = makeEntry(prior.sid, prior.patient, prior.symptom, severity, duration);
  updated.rev = prior.rev + 1;
  i64 seq = registry.seqOf(sid);
  journal.record("UPDATE", sid, &prior, seq);
  registry.replace(updated, seq);
  vector<string> lines;
  lines.push_back("OK UPDATE " + sid + " " + to_string(severity) + " "
                  + to_string(duration) + " " + to_string(updated.rev));
  if (isHighSeverity(severity)) {
    lines.push_back("ALERT " + sid + " sev=" + to_string(severity));
  }
  return lines;
}

vector<string> handleRemove(Registry& registry, Journal& journal,
                            const Fields& fields) {
  requireKeys(fields, {"id"}, {});
  string sid = decodeId(fields.at("id"));
  const Entry* found = registry.find(sid);
  if (found == nullptr) {
    throw ProtocolError("NOT_FOUND");
  }
  Entry prior = *found;
  journal.record("REMOVE", sid, &prior, registry.seqOf(sid));
  registry.remove(sid);
  return {string("OK REMOVE ") + sid};
}

vector<string> handleRollback(Registry& registry, Journal& journal,
                              const Fields& fields) {
  requireKeys(fields, {"n"}, {});
  i64 count = decodeInt(fields.at("n"), 1, MAX_HISTORY);
  if (journal.size() == 0) {
    throw ProtocolError("EMPTY");
  }
  i64 applied = journal.rollback(registry, count);
  return {string("OK ROLLBACK ") + to_string(applied)};
}

}  // namespace engine
