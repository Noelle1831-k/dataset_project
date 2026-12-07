#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::domain;

namespace {

bool hasKey(const map<string, string> &kv, const string &key) {
    return kv.find(key) != kv.end();
}

string firstUnknown(const map<string, string> &kv, const vector<string> &allowed) {
    for (const auto &entry : kv) {
        bool found = false;
        for (size_t index = 0; index < allowed.size(); ++index) {
            if (allowed[index] == entry.first) {
                found = true;
                break;
            }
        }
        if (!found) {
            return entry.first;
        }
    }
    return "";
}

}  // namespace

vector<string> engine::fail(const string &code, const string &detail) {
    vector<string> out;
    out.push_back("ERR " + code + " " + detail);
    return out;
}

vector<string> engine::opRegister(Repository &reg, JournalLog &jrn, const Token &tok) {
    if (!tok.pos.empty()) {
        return fail("SYNTAX", "register takes key=value fields only");
    }
    vector<string> allowed;
    allowed.push_back("id");
    allowed.push_back("name");
    allowed.push_back("tier");
    allowed.push_back("category");
    allowed.push_back("spend");
    string bad = firstUnknown(tok.kv, allowed);
    if (!bad.empty()) {
        return fail("ARG", "unknown field " + bad);
    }
    for (size_t index = 0; index < allowed.size(); ++index) {
        if (!hasKey(tok.kv, allowed[index])) {
            return fail("ARG", "missing " + allowed[index]);
        }
    }
    const string &vid = tok.kv.at("id");
    if (!validIdent(vid, MAX_ID)) {
        return fail("ARG", "invalid id");
    }
    if (!validCell(tok.kv.at("name"), MAX_NAME)) {
        return fail("ARG", "invalid name");
    }
    if (!validCell(tok.kv.at("category"), MAX_CATEGORY)) {
        return fail("ARG", "invalid category");
    }
    i64 tierValue = 0;
    if (!decodeInt(tok.kv.at("tier"), TIER_MIN, TIER_MAX, tierValue)) {
        return fail("RANGE", "tier out of range");
    }
    i64 spendValue = 0;
    if (!decodeInt(tok.kv.at("spend"), 0, SPEND_MAX, spendValue)) {
        return fail("RANGE", "spend out of range");
    }
    if (reg.has(vid)) {
        return fail("DUPLICATE", "id " + vid);
    }
    jrn.record("REGISTER", reg.snapshot());
    Vendor vendor;
    vendor.vid = vid;
    vendor.name = tok.kv.at("name");
    vendor.tier = static_cast<int>(tierValue);
    vendor.category = tok.kv.at("category");
    vendor.spend = spendValue;
    vendor.seq = reg.nextSeq();
    reg.insert(vendor);
    vector<string> lines;
    lines.push_back("OK REGISTER id=" + vid + " tier=" + to_string(tierValue) + " spend="
                    + to_string(spendValue) + " status=" + vendor.status);
    return lines;
}

vector<string> engine::opUpdate(Repository &reg, JournalLog &jrn, const Token &tok) {
    if (tok.pos.size() != 1) {
        return fail("SYNTAX", "update needs exactly one id");
    }
    const string &vid = tok.pos[0];
    const map<string, string> &kv = tok.kv;
    if (kv.empty()) {
        return fail("ARG", "no fields supplied");
    }
    string bad = "";
    for (const auto &entry : kv) {
        if (!isUpdateField(entry.first)) {
            bad = entry.first;
            break;
        }
    }
    if (!bad.empty()) {
        return fail("ARG", "unknown field " + bad);
    }
    Vendor *vendor = reg.get(vid);
    if (vendor == nullptr) {
        return fail("NOT_FOUND", "id " + vid);
    }
    int changes = 0;
    string name = vendor->name;
    int tier = vendor->tier;
    string category = vendor->category;
    i64 spend = vendor->spend;
    string status = vendor->status;
    if (hasKey(kv, "name")) {
        if (!validCell(kv.at("name"), MAX_NAME)) {
            return fail("ARG", "invalid name");
        }
        name = kv.at("name");
        changes += 1;
    }
    if (hasKey(kv, "tier")) {
        i64 value = 0;
        if (!decodeInt(kv.at("tier"), TIER_MIN, TIER_MAX, value)) {
            return fail("RANGE", "tier out of range");
        }
        tier = static_cast<int>(value);
        changes += 1;
    }
    if (hasKey(kv, "category")) {
        if (!validCell(kv.at("category"), MAX_CATEGORY)) {
            return fail("ARG", "invalid category");
        }
        category = kv.at("category");
        changes += 1;
    }
    if (hasKey(kv, "spend")) {
        i64 value = 0;
        if (!decodeInt(kv.at("spend"), 0, SPEND_MAX, value)) {
            return fail("RANGE", "spend out of range");
        }
        spend = value;
        changes += 1;
    }
    if (hasKey(kv, "reason") && !hasKey(kv, "status")) {
        return fail("ARG", "reason without status");
    }
    if (hasKey(kv, "status")) {
        const string &next = kv.at("status");
        if (!validStatus(next)) {
            return fail("ARG", "unknown status");
        }
        status = next;
        if (status == STATUS_SUSPENDED) {
            string reason = hasKey(kv, "reason") ? kv.at("reason") : "";
            if (reason.size() < 3) {
                return fail("POLICY", "suspension requires reason");
            }
        }
        changes += 1;
    }
    if (changes == 0) {
        return fail("ARG", "no effective change");
    }
    jrn.record("UPDATE", reg.snapshot());
    vendor->name = name;
    vendor->tier = tier;
    vendor->category = category;
    reg.respend(*vendor, spend);
    reg.restatus(*vendor, status);
    vector<string> lines;
    lines.push_back("OK UPDATE id=" + vid + " fields=" + to_string(changes) + " status="
                    + vendor->status + " perf=" + to_string(vendor->perf()) + " risk="
                    + to_string(vendor->risk()));
    return lines;
}

vector<string> engine::opRemove(Repository &reg, JournalLog &jrn, const Token &tok) {
    if (tok.pos.size() != 1 || !tok.kv.empty()) {
        return fail("SYNTAX", "remove needs exactly one id");
    }
    const string &vid = tok.pos[0];
    if (!reg.has(vid)) {
        return fail("NOT_FOUND", "id " + vid);
    }
    jrn.record("REMOVE", reg.snapshot());
    reg.drop(vid);
    vector<string> lines;
    lines.push_back("OK REMOVE id=" + vid + " remaining=" + to_string(reg.count()));
    return lines;
}

vector<string> engine::opRate(Repository &reg, JournalLog &jrn, const Token &tok) {
    if (tok.pos.size() != 1) {
        return fail("SYNTAX", "rate needs exactly one id");
    }
    const string &vid = tok.pos[0];
    vector<string> scoreOnly;
    scoreOnly.push_back("score");
    string badScore = firstUnknown(tok.kv, scoreOnly);
    if (!badScore.empty()) {
        return fail("ARG", "unknown field " + badScore);
    }
    if (!hasKey(tok.kv, "score")) {
        return fail("ARG", "missing score");
    }
    i64 scoreValue = 0;
    if (!decodeInt(tok.kv.at("score"), 0, SCORE_MAX, scoreValue)) {
        return fail("RANGE", "score out of range");
    }
    Vendor *vendor = reg.get(vid);
    if (vendor == nullptr) {
        return fail("NOT_FOUND", "id " + vid);
    }
    if (ratingBlocked(vendor->status)) {
        return fail("POLICY", "vendor suspended");
    }
    jrn.record("RATE", reg.snapshot());
    vendor->scores.push_back(static_cast<int>(scoreValue));
    string oldStatus = vendor->status;
    string newStatus = nextStatus(oldStatus, static_cast<int>(scoreValue), vendor->spend,
                                 vendor->scores);
    reg.restatus(*vendor, newStatus);
    vector<string> alerts;
    if (scoreValue < 40) {
        alerts.push_back("ALERT LOW_SCORE id=" + vid + " score=" + to_string(scoreValue));
    }
    if (newStatus != oldStatus && newStatus == STATUS_PROBATION) {
        alerts.push_back("ALERT PROBATION id=" + vid + " perf=" + to_string(vendor->perf()));
    }
    if (newStatus != oldStatus && newStatus == STATUS_SUSPENDED) {
        alerts.push_back("ALERT SUSPENDED id=" + vid + " spend=" + to_string(vendor->spend));
    }
    vector<string> lines;
    lines.push_back("OK RATE id=" + vid + " score=" + to_string(scoreValue) + " perf="
                    + to_string(vendor->perf()) + " status=" + vendor->status + " alerts="
                    + to_string(alerts.size()));
    for (size_t index = 0; index < alerts.size(); ++index) {
        lines.push_back(alerts[index]);
    }
    return lines;
}

vector<string> engine::opRollback(Repository &reg, JournalLog &jrn, const Token &tok) {
    if (!tok.pos.empty()) {
        return fail("SYNTAX", "rollback takes n only");
    }
    vector<string> nOnly;
    nOnly.push_back("n");
    string badN = firstUnknown(tok.kv, nOnly);
    if (!badN.empty()) {
        return fail("ARG", "unknown field " + badN);
    }
    if (!hasKey(tok.kv, "n")) {
        return fail("ARG", "missing n");
    }
    i64 steps = 0;
    if (!decodeInt(tok.kv.at("n"), 1, 10000, steps)) {
        return fail("RANGE", "n out of range");
    }
    int wanted = static_cast<int>(steps);
    if (!jrn.canRollback(wanted)) {
        return fail("ROLLBACK", "only " + to_string(jrn.depth()) + " snapshots available");
    }
    vector<Vendor> snapshot;
    int count = jrn.rollback(wanted, snapshot);
    if (count > 0) {
        reg.restore(snapshot);
    }
    vector<string> lines;
    lines.push_back("OK ROLLBACK steps=" + to_string(count) + " vendors="
                    + to_string(reg.count()));
    return lines;
}
