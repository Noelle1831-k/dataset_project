#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

OpResult failure(const string& code) {
    OpResult result;
    result.code = code;
    return result;
}

void update_bounds(const string& field, i64& low, i64& high) {
    if (field == "volume") {
        low = 0;
        high = 50000;
    } else if (field == "capacity") {
        low = 100;
        high = 10000;
    } else {
        low = 5;
        high = 120;
    }
}

}  // namespace

Snapshot OperationEngine::snapshot() const {
    Snapshot frame;
    frame.segments = registry.snapshot();
    frame.alerts = alerts;
    return frame;
}

OpResult OperationEngine::register_segment(const vector<string>& args) {
    if (args.size() != 6) {
        return failure("BAD_ARITY");
    }
    const string& sid = args[0];
    const string& corridor = args[1];
    if (!is_token(sid) || !is_token(corridor)) {
        return failure("BAD_ID");
    }
    const i64 lows[4] = {100, 5, 100, 0};
    const i64 highs[4] = {100000, 120, 10000, 50000};
    i64 nums[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        IntResult parsed = parse_bounded(args[static_cast<size_t>(i + 2)],
                                         lows[i], highs[i]);
        if (!parsed.ok) {
            return failure(parsed.error);
        }
        nums[i] = parsed.value;
    }
    if (registry.lookup(sid) != nullptr) {
        return failure("DUPLICATE_ID");
    }
    journal.record(snapshot());
    registry.add(make_segment(sid, corridor, nums[0], nums[1], nums[2], nums[3]));
    OpResult result;
    result.ok = true;
    result.kind = "register";
    result.id = sid;
    result.corridor = corridor;
    return result;
}

OpResult OperationEngine::update_segment(const vector<string>& args) {
    if (args.size() != 3) {
        return failure("BAD_ARITY");
    }
    const string& sid = args[0];
    Segment* segment = registry.lookup(sid);
    if (segment == nullptr) {
        return failure("NOT_FOUND");
    }
    string field = parse_field(args[1]);
    if (field.empty()) {
        return failure("BAD_FIELD");
    }
    string value_text;
    if (field == "status") {
        value_text = parse_status(args[2]);
        if (value_text.empty()) {
            return failure("BAD_STATUS");
        }
    } else {
        i64 low = 0;
        i64 high = 0;
        update_bounds(field, low, high);
        IntResult parsed = parse_bounded(args[2], low, high);
        if (!parsed.ok) {
            return failure(parsed.error);
        }
        value_text = std::to_string(parsed.value);
    }
    journal.record(snapshot());
    if (field == "status") {
        segment->status = value_text;
    } else if (field == "volume") {
        segment->volume_vph = std::stoll(value_text);
    } else if (field == "capacity") {
        segment->capacity_vph = std::stoll(value_text);
    } else {
        segment->freeflow_kph = std::stoll(value_text);
    }
    OpResult result;
    result.ok = true;
    result.kind = "update";
    result.id = sid;
    result.field = field;
    result.value_text = value_text;
    return result;
}

OpResult OperationEngine::forecast(const string& sid, i64 hour) {
    Segment* segment = registry.lookup(sid);
    if (segment == nullptr) {
        return failure("NOT_FOUND");
    }
    if (segment->status == "CLOSED") {
        return failure("SEGMENT_CLOSED");
    }
    Forecast prediction = predict(*segment, hour);
    if (prediction.alert != 0) {
        journal.record(snapshot());
        alerts += 1;
    }
    OpResult result;
    result.ok = true;
    result.kind = "predict";
    result.id = sid;
    result.segment = *segment;
    result.forecast = prediction;
    return result;
}

OpResult OperationEngine::rollback(i64 steps) {
    Snapshot target;
    i64 restored = journal.rollback(steps, target);
    if (steps > 0 && restored == 0) {
        return failure("NO_HISTORY");
    }
    if (restored > 0) {
        registry.restore(target.segments);
        alerts = target.alerts;
    }
    OpResult result;
    result.ok = true;
    result.kind = "rollback";
    result.requested = steps;
    result.restored = restored;
    return result;
}
