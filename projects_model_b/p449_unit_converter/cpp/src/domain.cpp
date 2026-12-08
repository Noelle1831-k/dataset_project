#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::dom_create(const string& id, const string& category,
                          const string& from, const string& to,
                          i64 factor, i64 offset, Record& record) {
    if (factor < 1 || factor > MAX_INT) {
        return Status::BadInt;
    }
    record.id = id;
    record.category = category;
    record.from = from;
    record.to = to;
    record.factor = factor;
    record.offset = offset;
    record.uses = 0;
    return Status::Ok;
}

Status engine::dom_update(Record& record, bool has_factor, i64 factor,
                          bool has_offset, i64 offset) {
    if (!has_factor && !has_offset) {
        return Status::BadSyntax;
    }
    if (has_factor && (factor < 1 || factor > MAX_INT)) {
        return Status::BadInt;
    }
    if (has_factor) {
        record.factor = factor;
    }
    if (has_offset) {
        record.offset = offset;
    }
    return Status::Ok;
}

i64 engine::dom_convert(const Record& record, i64 value) {
    const i64 product = value * record.factor;
    const i64 magnitude = (product < 0 ? -product : product) / SCALE;
    const i64 quotient = product < 0 ? -magnitude : magnitude;
    return quotient + record.offset;
}
