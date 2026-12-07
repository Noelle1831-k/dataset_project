#include "common.hpp"

namespace engine {

i64 utilBps(const Envelope &env) {
  if (env.limit <= 0) {
    return 0;
  }
  return (env.spent * FULL_BPS) / env.limit;
}

std::string statusOf(const Envelope &env) {
  if (env.spent > env.limit) {
    return "OVER";
  }
  if (utilBps(env) >= NEAR_BPS) {
    return "NEAR";
  }
  return "OK";
}

i64 remainingOf(const Envelope &env) {
  return env.limit - env.spent;
}

bool matchesMode(const Envelope &env, const std::string &mode) {
  if (mode == "ALL") {
    return true;
  }
  return statusOf(env) == mode;
}

bool isMode(const std::string &token) {
  return token == "ALL" || token == "OK" || token == "NEAR" || token == "OVER";
}

Snapshot snapshotOf(const std::vector<Envelope> &envelopes, i64 alerts) {
  Snapshot snap;
  snap.alerts = alerts;
  snap.entries = envelopes;
  return snap;
}

std::vector<Envelope> restoreSnapshot(const Snapshot &snap, i64 &alertsOut) {
  alertsOut = snap.alerts;
  return snap.entries;
}

}  // namespace engine
