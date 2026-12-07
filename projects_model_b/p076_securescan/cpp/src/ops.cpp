#include "common.hpp"

using namespace std;

namespace engine {

Result opsRegister(Registry &registry, Journal &journal,
                   const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return resErr("SYNTAX");
    }
    const string &scanId = tokens[1];
    const string &target = tokens[2];
    const string &category = tokens[4];
    if (!lexValidId(scanId)) {
        return resErr("BAD_ID");
    }
    if (!lexValidTarget(target)) {
        return resErr("BAD_TARGET");
    }
    i64 risk = 0;
    if (!lexParseInt(tokens[3], 0, kMaxRisk, risk)) {
        return resErr("BAD_RISK");
    }
    if (!domValidCategory(category)) {
        return resErr("BAD_CATEGORY");
    }
    i64 sizeKb = 0;
    if (!lexParseInt(tokens[5], 0, kMaxSize, sizeKb)) {
        return resErr("BAD_SIZE");
    }
    if (registry.exists(scanId)) {
        return resErr("DUP_ID");
    }
    Entity entity = domNewEntity(scanId, target, risk, category, sizeKb, "OPEN");
    registry.add(entity);
    journal.recordRegister(scanId);
    return resLine("OK REGISTER " + scanId + " risk=" + to_string(risk) +
                   " threat=" + to_string(domThreat(risk, category)) +
                   " severity=" + domSeverity(risk));
}

Result opsUpdate(Registry &registry, Journal &journal,
                 const vector<string> &tokens) {
    if (tokens.size() < 3) {
        return resErr("SYNTAX");
    }
    const string &scanId = tokens[1];
    if (!lexValidId(scanId)) {
        return resErr("BAD_ID");
    }
    if (!registry.exists(scanId)) {
        return resErr("NO_ID");
    }
    map<string, string> fields;
    for (size_t index = 2; index < tokens.size(); index += 1) {
        string key;
        string value;
        if (!lexSplitKv(tokens[index], key, value)) {
            return resErr("BAD_ARG");
        }
        if ((key != "risk" && key != "status") ||
            fields.find(key) != fields.end()) {
            return resErr("BAD_FIELD");
        }
        fields[key] = value;
    }
    Entity entity;
    registry.get(scanId, entity);
    i64 risk = entity.risk;
    string status = entity.status;
    if (fields.find("risk") != fields.end()) {
        if (!lexParseInt(fields["risk"], 0, kMaxRisk, risk)) {
            return resErr("BAD_RISK");
        }
    }
    if (fields.find("status") != fields.end()) {
        status = fields["status"];
        if (!domValidStatus(status)) {
            return resErr("BAD_STATUS");
        }
    }
    if (status == "QUARANTINED" && risk < kQuarantineRisk) {
        return resErr("POLICY");
    }
    if (entity.status == "CLEARED" && status != "CLEARED") {
        return resErr("POLICY");
    }
    Entity updated = domNewEntity(entity.scanId, entity.target, risk,
                                  entity.category, entity.sizeKb, status);
    registry.replace(updated);
    journal.recordUpdate(scanId, entity.risk, entity.status);
    return resLine("OK UPDATE " + scanId + " risk=" + to_string(risk) +
                   " status=" + status + " threat=" +
                   to_string(domThreat(risk, entity.category)));
}

Result opsRemove(Registry &registry, Journal &journal,
                 const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return resErr("SYNTAX");
    }
    const string &scanId = tokens[1];
    if (!lexValidId(scanId)) {
        return resErr("BAD_ID");
    }
    Entity entity;
    if (!registry.remove(scanId, entity)) {
        return resErr("NO_ID");
    }
    journal.recordRemove(entity);
    return resLine("OK REMOVE " + scanId + " total=" +
                   to_string(registry.count()));
}

Result opsRollback(Registry &registry, Journal &journal,
                   const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return resErr("SYNTAX");
    }
    i64 count = 1;
    if (tokens.size() == 2 && !lexParseInt(tokens[1], 1, 100000, count)) {
        return resErr("BAD_ARG");
    }
    if (count > journal.depth()) {
        return resErr("RANGE");
    }
    i64 restored = journal.rollback(count, registry);
    return resLine("ROLLBACK n=" + to_string(count) + " restored=" +
                   to_string(restored) + " remaining=" +
                   to_string(journal.depth()));
}

}  // namespace engine
