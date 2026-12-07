#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const vector<string> STATUSES = {"OPEN", "INVESTIGATING", "MITIGATED", "CLOSED"};

string validate_status(const string& value) {
    for (const string& candidate : STATUSES) {
        if (candidate == value) {
            return value;
        }
    }
    fail(Status::BadArg);
}

int validate_severity(int value) {
    return static_cast<int>(bounded(value, 1, 5));
}

int validate_confidence(int value) {
    return static_cast<int>(bounded(value, 0, 100));
}

i64 risk_score(const Record& record) {
    return static_cast<i64>(record.severity) * 200 + record.confidence;
}

Record make_record(const Args& args) {
    Record record;
    record.id = decode_id(require_arg(args, "id"));
    record.severity = validate_severity(static_cast<int>(decode_int(require_arg(args, "severity"))));
    record.confidence = validate_confidence(static_cast<int>(decode_int(require_arg(args, "confidence"))));
    auto state = args.find("status");
    record.status = state == args.end() ? "OPEN" : validate_status(state->second);
    record.source = decode_text(require_arg(args, "source"));
    record.host = decode_text(require_arg(args, "host"));
    return record;
}

Record apply_update(const Record& record, const Args& changes) {
    Record updated = record;
    for (const auto& item : changes) {
        const string& key = item.first;
        const string& value = item.second;
        if (key == "severity") {
            updated.severity = validate_severity(static_cast<int>(decode_int(value)));
        } else if (key == "confidence") {
            updated.confidence = validate_confidence(static_cast<int>(decode_int(value)));
        } else if (key == "status") {
            updated.status = validate_status(value);
        } else if (key == "source") {
            updated.source = decode_text(value);
        } else if (key == "host") {
            updated.host = decode_text(value);
        } else {
            fail(Status::BadArg);
        }
    }
    return updated;
}

int compare_ids(const string& left, const string& right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

}  // namespace engine
