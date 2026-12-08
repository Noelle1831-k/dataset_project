#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const i64 kScoreCap = 10000;
const i64 kVolumeCap = 4000;
const i64 kAlertScore = 1500;

i64 baseWeight(const string &proto) {
    if (proto == "tcp") {
        return 20;
    }
    if (proto == "udp") {
        return 12;
    }
    return 8;
}

bool isSensitivePort(i64 port) {
    return port == 22 || port == 23 || port == 445 || port == 3389;
}

}  // namespace

i64 engine::scoreFlow(const string &proto, i64 bytes, i64 port) {
    i64 volume = (bytes / 1024) * 3;
    if (volume > kVolumeCap) {
        volume = kVolumeCap;
    }
    i64 portPoints = 0;
    if (port < 1024) {
        portPoints = 30;
    } else if (port >= 49152) {
        portPoints = 10;
    }
    i64 servicePoints = isSensitivePort(port) ? 150 : 0;
    i64 total = baseWeight(proto) + volume + portPoints + servicePoints;
    return total > kScoreCap ? kScoreCap : total;
}

Severity engine::severityFor(i64 score) {
    if (score >= 3000) {
        return Severity::Critical;
    }
    if (score >= 1500) {
        return Severity::High;
    }
    if (score >= 600) {
        return Severity::Medium;
    }
    return Severity::Low;
}

string engine::severityName(Severity level) {
    if (level == Severity::Critical) {
        return "CRITICAL";
    }
    if (level == Severity::High) {
        return "HIGH";
    }
    if (level == Severity::Medium) {
        return "MEDIUM";
    }
    return "LOW";
}

int engine::severityIndex(Severity level) {
    return static_cast<int>(level);
}

int engine::alertFor(i64 score) { return score >= kAlertScore ? 1 : 0; }

Flow engine::createFlow(const string &id, const string &src, const string &dst,
                        const string &proto, i64 bytes, i64 port) {
    Flow flow;
    flow.id = id;
    flow.src = src;
    flow.dst = dst;
    flow.proto = proto;
    flow.bytes = bytes;
    flow.port = port;
    flow.score = scoreFlow(proto, bytes, port);
    flow.severity = severityFor(flow.score);
    flow.alert = alertFor(flow.score);
    return flow;
}

Flow engine::rescoreFlow(const Flow &flow, i64 bytes) {
    Flow next = flow;
    next.bytes = bytes;
    next.score = scoreFlow(flow.proto, bytes, flow.port);
    next.severity = severityFor(next.score);
    next.alert = alertFor(next.score);
    return next;
}

Flow engine::cloneFlow(const Flow &flow) { return Flow(flow); }
