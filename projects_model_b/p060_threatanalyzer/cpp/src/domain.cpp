#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> sources = {"net", "log", "user", "host"};
const vector<string> categories = {"malware", "phish", "intrusion", "anomaly", "exfil"};
const vector<string> statuses = {"open", "triage", "closed"};
const string &checked(const string &value, const vector<string> &allowed) {
    if (find(allowed.begin(), allowed.end(), value) == allowed.end()) fail("value");
    return value;
}
}

i64 Threat::risk() const { return severity * 100 + confidence; }

Threat engine::make_threat(const map<string, string> &fields) {
    for (const string &key : {"id", "severity", "confidence", "source", "category"}) {
        if (!fields.count(key)) fail("arg");
    }
    Threat threat;
    threat.id = parse_id(fields.at("id"));
    threat.severity = parse_int(fields.at("severity"), 1, 10);
    threat.confidence = parse_int(fields.at("confidence"), 0, 100);
    threat.source = checked(fields.at("source"), sources);
    threat.category = checked(fields.at("category"), categories);
    threat.status = fields.count("status") ? checked(fields.at("status"), statuses) : "open";
    return threat;
}

void engine::apply_field(Threat &threat, const string &key, const string &value) {
    if (key == "severity") threat.severity = parse_int(value, 1, 10);
    else if (key == "confidence") threat.confidence = parse_int(value, 0, 100);
    else if (key == "status") threat.status = checked(value, statuses);
    else if (key == "source") threat.source = checked(value, sources);
    else if (key == "category") threat.category = checked(value, categories);
    else fail("syntax");
}

bool engine::same_threat(const Threat &left, const Threat &right) {
    return left.id == right.id && left.severity == right.severity && left.confidence == right.confidence &&
           left.source == right.source && left.category == right.category && left.status == right.status;
}
