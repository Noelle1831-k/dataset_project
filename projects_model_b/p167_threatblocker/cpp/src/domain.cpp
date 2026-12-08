#include "common.hpp"

using namespace std;

namespace engine {

i64 Entity::score() const {
  return (severity * confidence) / 10000;
}

Status dom_make(const string& ident, const string& channel, i64 severity,
                i64 confidence, i64 nbytes, Entity& out) {
  if (find(kChannels.begin(), kChannels.end(), channel) == kChannels.end()) {
    return Status::BadArg;
  }
  if (severity < 0 || severity > kSeverityMax) {
    return Status::BadArg;
  }
  if (confidence < 0 || confidence > kConfidenceMax) {
    return Status::BadArg;
  }
  if (nbytes < 0 || nbytes > kBytesMax) {
    return Status::BadArg;
  }
  out.ident = ident;
  out.channel = channel;
  out.status = "ACTIVE";
  out.severity = severity;
  out.confidence = confidence;
  out.nbytes = nbytes;
  return Status::Ok;
}

string dom_target(const string& mode) {
  if (mode == "BLOCK") {
    return "BLOCKED";
  }
  if (mode == "QUARANTINE") {
    return "QUARANTINED";
  }
  if (mode == "CLEAR") {
    return "CLEARED";
  }
  return "";
}

i64 dom_floor(const string& status) {
  if (status == "BLOCKED") {
    return kBlockFloor;
  }
  if (status == "QUARANTINED") {
    return kQuarantineFloor;
  }
  return 0;
}

void dom_auto(i64 score, string& status, int& auto_flag) {
  auto_flag = 0;
  if (score >= kAutoBlockScore && (status == "ACTIVE" || status == "QUARANTINED")) {
    status = "BLOCKED";
    auto_flag = 1;
  }
}

}  // namespace engine
