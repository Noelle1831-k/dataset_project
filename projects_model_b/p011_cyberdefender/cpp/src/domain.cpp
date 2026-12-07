#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

Validation engine::validateRanges(int severity, int confidence) {
  if (severity < 1 || severity > 5) {
    return {Status::BadArg, "severity"};
  }
  if (confidence < 0 || confidence > 10000) {
    return {Status::BadArg, "confidence"};
  }
  return {Status::Ok, ""};
}

Threat engine::makeThreat(const string& id, int severity, int confidence,
                  const string& source) {
  Validation check = validateRanges(severity, confidence);
  if (check.status != Status::Ok) {
    throw ProtocolError("ARG");
  }
  Threat threat;
  threat.id = id;
  threat.severity = severity;
  threat.confidence = confidence;
  threat.source = source;
  threat.status = "OPEN";
  threat.revision = 0;
  return threat;
}

i64 engine::riskOf(const Threat& threat) {
  return static_cast<i64>(threat.severity) * 10000 + static_cast<i64>(threat.confidence);
}

Threat engine::cloneThreat(const Threat& threat) {
  return threat;
}

string engine::parseStatus(const string& token) {
  string value = token;
  for (char& ch : value) {
    ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  }
  if (value != "OPEN" && value != "MITIGATED" && value != "IGNORED") {
    throw ProtocolError("ARG");
  }
  return value;
}

bool engine::transitionAllowed(const string& oldStatus, const string& newStatus) {
  if (oldStatus == newStatus) {
    return true;
  }
  if (oldStatus == "OPEN") {
    return newStatus == "MITIGATED" || newStatus == "IGNORED";
  }
  if (oldStatus == "MITIGATED" || oldStatus == "IGNORED") {
    return newStatus == "OPEN";
  }
  return false;
}

bool engine::shouldAlert(const Threat& threat) {
  return threat.status == "OPEN" && threat.severity >= 4 && threat.confidence >= 8500;
}

string engine::alertLine(const Threat& threat) {
  return "ALERT CRITICAL id=" + threat.id +
         " severity=" + to_string(threat.severity) +
         " confidence=" + to_string(threat.confidence) +
         " risk=" + to_string(riskOf(threat));
}
