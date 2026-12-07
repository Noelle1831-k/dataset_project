#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine() {}

vector<string> OperationEngine::cmdRegister(const vector<string> &args) {
    string aid = decodeName(args[0], 16);
    string sport = decodeWord(args[1]);
    applyRegister(aid, sport, true);
    return {"OK REGISTER id=" + aid + " sport=" + sport};
}

vector<string> OperationEngine::cmdCapture(const vector<string> &args) {
    string aid = decodeName(args[0], 16);
    i64 tick = decodeInt(args[1], TICK_MIN, TICK_MAX);
    string joint = decodeWord(args[2]);
    i64 angle = decodeInt(args[3], ANGLE_MIN, ANGLE_MAX);
    i64 accuracy = applyCapture(aid, tick, joint, angle, true);
    string line = "OK CAPTURE id=" + aid;
    line += " tick=" + to_string(tick);
    line += " joint=" + joint;
    line += " angle=" + to_string(angle);
    line += " accuracy=" + to_string(accuracy);
    return {line};
}

vector<string> OperationEngine::cmdEval(const vector<string> &args) {
    string aid = decodeName(args[0], 16);
    const Athlete &athlete = repo_.get(aid);
    return {renderEval(aid, evaluateMetrics(athlete))};
}

vector<string> OperationEngine::cmdReport(const vector<string> &args) {
    string aid = decodeName(args[0], 16);
    const Athlete &athlete = repo_.get(aid);
    return {renderReport(aid, evaluateMetrics(athlete))};
}

vector<string> OperationEngine::cmdRollback(const vector<string> &args) {
    i64 depth = decodeInt(args[0], 1, TICK_MAX);
    size_t remaining = journal_.truncate(static_cast<size_t>(depth));
    rebuild();
    return {"OK ROLLBACK undone=" + to_string(depth) + " seq=" + to_string(remaining)};
}

void OperationEngine::applyRegister(const string &aid, const string &sport, bool record) {
    Athlete athlete = buildAthlete(aid, sport);
    repo_.add(athlete);
    if (record) {
        journal_.record("REGISTER", {aid, sport});
    }
}

i64 OperationEngine::applyCapture(const string &aid, i64 tick, const string &joint, i64 angle, bool record) {
    Athlete &athlete = repo_.get(aid);
    i64 accuracy = repo_.storeSample(athlete, tick, joint, angle);
    if (record) {
        journal_.record("CAPTURE", {aid, to_string(tick), joint, to_string(angle)});
    }
    return accuracy;
}

void OperationEngine::rebuild() {
    repo_ = Registry();
    vector<string> entries = journal_.snapshot();
    for (const string &entry : entries) {
        ParsedLine parsed = parseLine(entry);
        replay(parsed.command, parsed.args);
    }
}

void OperationEngine::replay(const string &command, const vector<string> &args) {
    if (command == "REGISTER") {
        applyRegister(decodeName(args[0], 16), decodeWord(args[1]), false);
    } else if (command == "CAPTURE") {
        applyCapture(
            decodeName(args[0], 16),
            decodeInt(args[1], TICK_MIN, TICK_MAX),
            decodeWord(args[2]),
            decodeInt(args[3], ANGLE_MIN, ANGLE_MAX),
            false);
    } else {
        throw EngineError("UNKNOWN_CMD");
    }
}

}  // namespace engine
