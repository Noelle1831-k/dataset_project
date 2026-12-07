#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool isField(const string &field) {
    return field == "goals" || field == "assists" ||
           field == "minutes" || field == "rating";
}

bool parseRecordId(const string &text, i64 &rec) {
    if (text.size() < 2 || text[0] != 'R') {
        return false;
    }
    string digits = text.substr(1);
    if (digits.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return parseInteger(digits, rec);
}
} // namespace

OperationEngine::OperationEngine(Registry &registryRef, Journal &journalRef)
    : registry(registryRef), journal_(journalRef) {}

Reply OperationEngine::fail(const string &code) const {
    return Reply{false, {"ERR " + code}};
}

Reply OperationEngine::handle(const string &command, const vector<string> &tokens) {
    Args args;
    parseArgs(tokens, 1, args);
    if (command == "REGISTER") {
        return registerAthlete(args);
    }
    if (command == "LOG") {
        return logMatch(args);
    }
    if (command == "UPDATE") {
        return updateRecord(args);
    }
    if (command == "REMOVE") {
        return removeRecord(args);
    }
    if (command == "ROLLBACK") {
        return rollback(args);
    }
    return fail("CMD");
}

Reply OperationEngine::registerAthlete(const Args &args) {
    if (!exactKeys(args, {"athlete", "sport", "position"})) {
        return fail("SYNTAX");
    }
    Athlete athlete;
    if (!makeAthlete(args.at("athlete"), args.at("sport"), args.at("position"), athlete)) {
        return fail("ARG");
    }
    if (registry.getAthlete(athlete.athlete) != nullptr) {
        return fail("DUP_ID");
    }
    journal_.capture(registry);
    registry.addAthlete(athlete);
    return Reply{true, {"OK REGISTER athlete=" + athlete.athlete + " sport=" +
                        athlete.sport + " position=" + athlete.position}};
}

Reply OperationEngine::logMatch(const Args &args) {
    if (!exactKeys(args, {"athlete", "match", "goals", "assists", "minutes", "rating"})) {
        return fail("SYNTAX");
    }
    i64 values[4];
    const char *names[4] = {"goals", "assists", "minutes", "rating"};
    for (int index = 0; index < 4; ++index) {
        if (!intKey(args, names[index], values[index])) {
            return fail("ARG");
        }
    }
    string athleteId = args.at("athlete");
    string match = args.at("match");
    if (!validToken(athleteId) || !validToken(match)) {
        return fail("ARG");
    }
    if (registry.getAthlete(athleteId) == nullptr) {
        return fail("NOT_FOUND");
    }
    for (int index = 0; index < 4; ++index) {
        if (!fieldInRange(names[index], values[index])) {
            return fail("BOUNDS");
        }
    }
    if (registry.matchExists(athleteId, match)) {
        return fail("DUP_MATCH");
    }
    journal_.capture(registry);
    i64 rec = registry.nextRecordId();
    Record record;
    makeRecord(rec, athleteId, match, values[0], values[1], values[2], values[3], record);
    registry.addRecord(record);
    return Reply{true, {"OK LOG rec=R" + to_string(rec) + " athlete=" +
                        athleteId + " match=" + match}};
}

Reply OperationEngine::updateRecord(const Args &args) {
    if (!exactKeys(args, {"rec", "field", "value"})) {
        return fail("SYNTAX");
    }
    if (!isField(args.at("field"))) {
        return fail("ARG");
    }
    i64 recId = 0;
    if (!parseRecordId(args.at("rec"), recId)) {
        return fail("ARG");
    }
    i64 value = 0;
    if (!intKey(args, "value", value)) {
        return fail("ARG");
    }
    if (registry.getRecord(recId) == nullptr) {
        return fail("NOT_FOUND");
    }
    if (!fieldInRange(args.at("field"), value)) {
        return fail("BOUNDS");
    }
    journal_.capture(registry);
    registry.setRecordField(recId, args.at("field"), value);
    return Reply{true, {"OK UPDATE rec=R" + to_string(recId) + " field=" +
                        args.at("field") + " value=" + to_string(value)}};
}

Reply OperationEngine::removeRecord(const Args &args) {
    if (!exactKeys(args, {"rec"})) {
        return fail("SYNTAX");
    }
    i64 recId = 0;
    if (!parseRecordId(args.at("rec"), recId)) {
        return fail("ARG");
    }
    const Record *record = registry.getRecord(recId);
    if (record == nullptr) {
        return fail("NOT_FOUND");
    }
    string athleteId = record->athlete;
    journal_.capture(registry);
    registry.removeRecord(recId);
    return Reply{true, {"OK REMOVE rec=R" + to_string(recId) + " athlete=" + athleteId}};
}

Reply OperationEngine::rollback(const Args &args) {
    if (!exactKeys(args, {"steps"})) {
        return fail("SYNTAX");
    }
    i64 steps = 0;
    if (!intKey(args, "steps", steps)) {
        return fail("ARG");
    }
    string code = journal_.canUndo(steps);
    if (!code.empty()) {
        return fail(code);
    }
    journal_.undo(registry, steps);
    return Reply{true, {"OK ROLLBACK steps=" + to_string(steps) +
                        " history=" + to_string(journal_.depth())}};
}
