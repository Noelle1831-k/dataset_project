#include "common.hpp"

using namespace std;

namespace engine {

namespace {

Lines fail(const string &code) {
    return {"ERR " + code};
}

bool hasKey(const map<string, string> &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

string lowerAscii(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

} // namespace

Lines OperationEngine::registerCamera(const vector<string> &args) {
    if (args.size() != 3) {
        return fail("ARG_COUNT");
    }
    string cid;
    if (!lex::cleanId(args[0], cid)) {
        return fail("BAD_ID");
    }
    string zone;
    if (!lex::cleanZone(args[1], zone)) {
        return fail("BAD_ZONE");
    }
    i64 priority = 0;
    if (!lex::parseInteger(args[2], priority)) {
        return fail("BAD_NUMBER");
    }
    if (priority < 1 || priority > 5) {
        return fail("BAD_PRIORITY");
    }
    if (registry_.find(cid) != nullptr) {
        return fail("DUPLICATE");
    }
    Camera camera = dom::buildCamera(cid, zone, static_cast<int>(priority));
    journal_.record("REGISTER", registry_.snapshot());
    registry_.add(camera);
    return {"OK REGISTER id=" + cid + " zone=" + zone +
            " priority=" + to_string(priority)};
}

Lines OperationEngine::updateCamera(const vector<string> &args) {
    if (args.size() != 3) {
        return fail("ARG_COUNT");
    }
    string cid;
    if (!lex::cleanId(args[0], cid)) {
        return fail("BAD_ID");
    }
    string status = dom::normalizeStatus(args[1]);
    if (status.empty()) {
        return fail("BAD_STATUS");
    }
    i64 priority = 0;
    if (!lex::parseInteger(args[2], priority)) {
        return fail("BAD_NUMBER");
    }
    if (priority < 1 || priority > 5) {
        return fail("BAD_PRIORITY");
    }
    Camera *camera = registry_.find(cid);
    if (camera == nullptr) {
        return fail("NOT_FOUND");
    }
    journal_.record("UPDATE", registry_.snapshot());
    camera->status = status;
    camera->priority = static_cast<int>(priority);
    return {"OK UPDATE id=" + cid + " status=" + status +
            " priority=" + to_string(priority) +
            " risk=" + to_string(dom::cameraRisk(*camera))};
}

Lines OperationEngine::recordEvent(const vector<string> &args) {
    if (args.size() != 3) {
        return fail("ARG_COUNT");
    }
    string cid;
    if (!lex::cleanId(args[0], cid)) {
        return fail("BAD_ID");
    }
    i64 severity = 0;
    if (!lex::parseInteger(args[1], severity)) {
        return fail("BAD_NUMBER");
    }
    if (severity < 1 || severity > 5) {
        return fail("BAD_RANGE");
    }
    string kind = dom::normalizeKind(args[2]);
    if (kind.empty()) {
        return fail("BAD_KIND");
    }
    Camera *camera = registry_.find(cid);
    if (camera == nullptr) {
        return fail("NOT_FOUND");
    }
    i64 before = dom::cameraRisk(*camera);
    journal_.record("EVENT", registry_.snapshot());
    camera->load += dom::eventDelta(severity, kind);
    camera->events += 1;
    registry_.totalEvents += 1;
    i64 after = dom::cameraRisk(*camera);
    if (before < ALERT_LEVEL && after >= ALERT_LEVEL) {
        camera->alerts += 1;
        registry_.totalAlerts += 1;
    }
    return {"OK EVENT id=" + cid + " severity=" + to_string(severity) +
            " kind=" + kind + " risk=" + to_string(after) +
            " alerts=" + to_string(camera->alerts)};
}

Lines OperationEngine::removeCamera(const vector<string> &args) {
    if (args.size() != 1) {
        return fail("ARG_COUNT");
    }
    string cid;
    if (!lex::cleanId(args[0], cid)) {
        return fail("BAD_ID");
    }
    if (registry_.find(cid) == nullptr) {
        return fail("NOT_FOUND");
    }
    journal_.record("REMOVE", registry_.snapshot());
    registry_.remove(cid);
    return {"OK REMOVE id=" + cid};
}

Lines OperationEngine::filterCameras(const vector<string> &args) {
    lex::PairResult parsed = lex::parsePairs(
        args, {"zone", "status", "minrisk", "sort", "top"});
    if (!parsed.ok) {
        return fail(parsed.error);
    }
    bool hasZone = hasKey(parsed.pairs, "zone");
    string zone;
    if (hasZone && parsed.pairs["zone"] != "*") {
        if (!lex::cleanZone(parsed.pairs["zone"], zone)) {
            return fail("BAD_ZONE");
        }
    } else {
        hasZone = false;
    }
    bool hasStatus = hasKey(parsed.pairs, "status");
    string status;
    if (hasStatus && parsed.pairs["status"] != "*") {
        status = dom::normalizeStatus(parsed.pairs["status"]);
        if (status.empty()) {
            return fail("BAD_STATUS");
        }
    } else {
        hasStatus = false;
    }
    i64 minRisk = 0;
    if (hasKey(parsed.pairs, "minrisk")) {
        if (!lex::parseInteger(parsed.pairs["minrisk"], minRisk)) {
            return fail("BAD_NUMBER");
        }
        if (minRisk < 0 || minRisk > 1000) {
            return fail("BAD_RANGE");
        }
    }
    string mode = hasKey(parsed.pairs, "sort")
                       ? lowerAscii(parsed.pairs["sort"])
                       : "risk";
    if (mode != "risk" && mode != "id" && mode != "events") {
        return fail("BAD_SORT");
    }
    i64 topValue = 10;
    if (hasKey(parsed.pairs, "top")) {
        if (!lex::parseInteger(parsed.pairs["top"], topValue)) {
            return fail("BAD_NUMBER");
        }
        if (topValue < 1 || topValue > 50) {
            return fail("BAD_RANGE");
        }
    }
    vector<Camera> chosen = srch::selectCameras(
        registry_.values(), hasZone, zone, hasStatus, status, minRisk, mode,
        static_cast<int>(topValue));
    Lines lines = {"MATCH count=" + to_string(chosen.size())};
    for (const Camera &camera : chosen) {
        lines.push_back(met::renderCamera(camera));
    }
    return lines;
}

Lines OperationEngine::report(const vector<string> &args) {
    if (!args.empty()) {
        return fail("ARG_COUNT");
    }
    return {met::buildReport(registry_)};
}

Lines OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) {
        return fail("ARG_COUNT");
    }
    i64 steps = 0;
    if (!lex::parseInteger(args[0], steps)) {
        return fail("BAD_NUMBER");
    }
    if (steps < 1 || steps > 100) {
        return fail("BAD_RANGE");
    }
    if (journal_.depth() == 0) {
        return fail("EMPTY");
    }
    if (!journal_.canRollback(static_cast<int>(steps))) {
        return fail("RANGE");
    }
    int applied = journal_.rollback(registry_, static_cast<int>(steps));
    return {"OK ROLLBACK steps=" + to_string(applied) +
            " remaining=" + to_string(journal_.depth())};
}

Lines OperationEngine::dispatch(const string &command,
                                const vector<string> &args) {
    if (command == "REGISTER") {
        return registerCamera(args);
    }
    if (command == "UPDATE") {
        return updateCamera(args);
    }
    if (command == "EVENT") {
        return recordEvent(args);
    }
    if (command == "REMOVE") {
        return removeCamera(args);
    }
    if (command == "FILTER") {
        return filterCameras(args);
    }
    if (command == "REPORT") {
        return report(args);
    }
    if (command == "ROLLBACK") {
        return rollback(args);
    }
    return fail("UNKNOWN_COMMAND");
}

} // namespace engine
