#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> &engine::kind_values() {
    static const vector<string> values = {"FILE", "APP", "PROCESS"};
    return values;
}

const vector<string> &engine::verdict_values() {
    static const vector<string> values = {"CLEAN", "SUSPECT", "MALWARE", "RANSOMWARE"};
    return values;
}

bool engine::valid_id(const string &value) {
    if (value.empty() || value.size() > 32) return false;
    for (char ch : value) {
        const unsigned char plain = static_cast<unsigned char>(ch);
        if (!isalnum(plain) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool engine::valid_name(const string &value) {
    if (value.empty() || value.size() > 40) return false;
    for (char ch : value) {
        const unsigned char plain = static_cast<unsigned char>(ch);
        if (!isalnum(plain) && ch != '.' && ch != '_' && ch != '-'
                && ch != '/') {
            return false;
        }
    }
    return true;
}

string engine::normalize_enum(const string &raw,
                              const vector<string> &allowed,
                              const string &code) {
    const string value = upper_copy(raw);
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        throw EngineError(code);
    }
    return value;
}

string engine::risk_band(i64 score) {
    if (score >= 8000) return "CRITICAL";
    if (score >= 5000) return "HIGH";
    if (score >= 2000) return "GUARDED";
    return "LOW";
}

string engine::action_for(const string &verdict) {
    if (verdict == "RANSOMWARE") return "BLOCK";
    if (verdict == "MALWARE") return "QUARANTINE";
    if (verdict == "SUSPECT") return "REVIEW";
    return "ALLOW";
}

bool engine::is_alert(const ThreatRecord &record) {
    return record.verdict == "MALWARE" || record.verdict == "RANSOMWARE"
        || record.score >= 8000;
}

ThreatRecord engine::build_record(const string &id, const string &name,
                                  const string &kind, i64 score,
                                  const string &verdict) {
    if (!valid_id(id)) throw EngineError("ID");
    if (!valid_name(name)) throw EngineError("NAME");
    if (find(kind_values().begin(), kind_values().end(), kind)
            == kind_values().end()) {
        throw EngineError("KIND");
    }
    if (score < 0 || score > 10000) throw EngineError("SCORE");
    if (find(verdict_values().begin(), verdict_values().end(), verdict)
            == verdict_values().end()) {
        throw EngineError("VERDICT");
    }
    return ThreatRecord{id, name, kind, score, verdict};
}
