#include "common.hpp"

using namespace std;

namespace engine {

Entry makeEntry(const string& sid, const string& patient,
                const string& symptom, i64 severity, i64 duration) {
  if (severity < SEV_MIN || severity > SEV_MAX) {
    throw ProtocolError("BAD_ARG");
  }
  if (duration < 0 || duration > DUR_MAX) {
    throw ProtocolError("BAD_ARG");
  }
  Entry entry;
  entry.sid = sid;
  entry.patient = patient;
  entry.symptom = symptom;
  entry.severity = severity;
  entry.duration = duration;
  entry.rev = 1;
  return entry;
}

Entry restoreEntry(const Entry& data) {
  Entry entry;
  entry.sid = data.sid;
  entry.patient = data.patient;
  entry.symptom = data.symptom;
  entry.severity = data.severity;
  entry.duration = data.duration;
  entry.rev = data.rev;
  return entry;
}

string renderEntry(const Entry& entry) {
  string row = "ITEM " + entry.sid + " " + entry.patient + " " + entry.symptom;
  row += " " + to_string(entry.severity) + " " + to_string(entry.duration);
  row += " " + to_string(entry.rev);
  return row;
}

bool isHighSeverity(i64 severity) {
  return severity >= HIGH_SEV;
}

string statusName(Status status) {
  if (status == Status::BadArg) {
    return "BAD_ARG";
  }
  if (status == Status::NotFound) {
    return "NOT_FOUND";
  }
  if (status == Status::Empty) {
    return "EMPTY";
  }
  return "OK";
}

}  // namespace engine
