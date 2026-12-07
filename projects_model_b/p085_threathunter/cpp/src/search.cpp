#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

FilterSpec parse_filter(const vector<string>& tokens) {
    static const KeySet allowed = {
        "severity_min", "severity_max", "confidence_min", "confidence_max",
        "status", "source", "host", "sort", "limit",
    };
    Args args = parse_args(tokens);
    ensure_known(args, allowed);
    FilterSpec spec;
    if (args.count("severity_min") != 0) {
        spec.hasSeverityMin = true;
        spec.severityMin = static_cast<int>(bounded(decode_int(args["severity_min"]), 1, 5));
    }
    if (args.count("severity_max") != 0) {
        spec.hasSeverityMax = true;
        spec.severityMax = static_cast<int>(bounded(decode_int(args["severity_max"]), 1, 5));
    }
    if (args.count("confidence_min") != 0) {
        spec.hasConfidenceMin = true;
        spec.confidenceMin = static_cast<int>(bounded(decode_int(args["confidence_min"]), 0, 100));
    }
    if (args.count("confidence_max") != 0) {
        spec.hasConfidenceMax = true;
        spec.confidenceMax = static_cast<int>(bounded(decode_int(args["confidence_max"]), 0, 100));
    }
    if (args.count("status") != 0) {
        spec.status = validate_status(args["status"]);
    }
    if (args.count("source") != 0) {
        spec.source = decode_text(args["source"]);
    }
    if (args.count("host") != 0) {
        spec.host = decode_text(args["host"]);
    }
    if (args.count("sort") != 0) {
        spec.sort = args["sort"];
    }
    if (args.count("limit") != 0) {
        spec.limit = static_cast<int>(bounded(decode_int(args["limit"]), 0, 1000));
    }
    static const vector<string> sorts = {
        "id_asc", "id_desc", "risk_asc", "risk_desc", "confidence_asc",
        "confidence_desc", "severity_asc", "severity_desc",
    };
    if (find(sorts.begin(), sorts.end(), spec.sort) == sorts.end()) {
        fail(Status::BadArg);
    }
    return spec;
}

bool matches(const Record& record, const FilterSpec& spec) {
    if (spec.hasSeverityMin && record.severity < spec.severityMin) return false;
    if (spec.hasSeverityMax && record.severity > spec.severityMax) return false;
    if (spec.hasConfidenceMin && record.confidence < spec.confidenceMin) return false;
    if (spec.hasConfidenceMax && record.confidence > spec.confidenceMax) return false;
    if (!spec.status.empty() && record.status != spec.status) return false;
    if (!spec.source.empty() && record.source != spec.source) return false;
    if (!spec.host.empty() && record.host != spec.host) return false;
    return true;
}

vector<Record> ordered(vector<Record> records, const string& mode) {
    sort(records.begin(), records.end(), [&mode](const Record& left, const Record& right) {
        if (mode == "id_asc") return compare_ids(left.id, right.id) < 0;
        if (mode == "id_desc") return compare_ids(left.id, right.id) > 0;
        int primary = 0;
        if (mode == "risk_asc") primary = risk_score(left) < risk_score(right) ? -1 :
            risk_score(left) > risk_score(right) ? 1 : 0;
        if (mode == "risk_desc") primary = risk_score(left) > risk_score(right) ? -1 :
            risk_score(left) < risk_score(right) ? 1 : 0;
        if (mode == "confidence_asc") primary = left.confidence < right.confidence ? -1 :
            left.confidence > right.confidence ? 1 : 0;
        if (mode == "confidence_desc") primary = left.confidence > right.confidence ? -1 :
            left.confidence < right.confidence ? 1 : 0;
        if (mode == "severity_asc") primary = left.severity < right.severity ? -1 :
            left.severity > right.severity ? 1 : 0;
        if (mode == "severity_desc") primary = left.severity > right.severity ? -1 :
            left.severity < right.severity ? 1 : 0;
        if (primary != 0) return primary < 0;
        return compare_ids(left.id, right.id) < 0;
    });
    return records;
}

vector<Record> filter_records(const vector<Record>& records, const FilterSpec& spec) {
    vector<Record> selected;
    for (const Record& record : records) {
        if (matches(record, spec)) {
            selected.push_back(record);
        }
    }
    vector<Record> result = ordered(selected, spec.sort);
    if (static_cast<int>(result.size()) > spec.limit) {
        result.resize(static_cast<size_t>(spec.limit));
    }
    return result;
}

int parse_leaderboard(const vector<string>& tokens) {
    static const KeySet allowed = {"top"};
    Args args = parse_args(tokens);
    ensure_known(args, allowed);
    auto found = args.find("top");
    i64 raw = decode_int(found == args.end() ? "3" : found->second);
    return static_cast<int>(bounded(raw, 1, 20));
}

vector<Record> rank_records(const vector<Record>& records, int top) {
    vector<Record> result = ordered(records, "risk_desc");
    if (static_cast<int>(result.size()) > top) {
        result.resize(static_cast<size_t>(top));
    }
    return result;
}

}  // namespace engine
