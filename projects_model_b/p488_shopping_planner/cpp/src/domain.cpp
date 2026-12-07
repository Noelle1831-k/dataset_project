#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 bounded(i64 value, i64 low, i64 high) {
    if (value < low || value > high) {
        throw ProtocolError(Status::BadArg);
    }
    return value;
}

void requireFields(const Fields &fields, initializer_list<string> names) {
    for (const string &name : names) {
        if (!hasField(fields, name)) {
            throw ProtocolError(Status::BadArg);
        }
    }
}
}  // namespace

Item engine::buildItem(const Fields &fields) {
    allowedKeys(fields, {"id", "name", "cat", "qty", "cents", "priority"});
    requireFields(fields, {"id", "name", "cat", "qty", "cents", "priority"});
    Item item;
    item.id = fieldToken(fields, "id");
    item.name = fieldToken(fields, "name");
    item.cat = fieldToken(fields, "cat");
    if (item.id.size() > 16 || item.name.size() > 20 || item.cat.size() > 16) {
        throw ProtocolError(Status::BadArg);
    }
    item.qty = bounded(decodeInt(fields, "qty", 0), 1, 999);
    item.cents = bounded(decodeInt(fields, "cents", 0), 0, 99999);
    item.priority = bounded(decodeInt(fields, "priority", 0), 0, 100);
    return item;
}

Item engine::updateItem(const Item &item, const Fields &fields) {
    allowedKeys(fields, {"id", "qty", "cents", "priority"});
    if (!hasField(fields, "id")) {
        throw ProtocolError(Status::BadArg);
    }
    if (fields.size() == 1) {
        throw ProtocolError(Status::BadArg);
    }
    Item changed = item;
    changed.qty = bounded(decodeInt(fields, "qty", item.qty), 1, 999);
    changed.cents = bounded(decodeInt(fields, "cents", item.cents), 0, 99999);
    changed.priority = bounded(decodeInt(fields, "priority", item.priority), 0, 100);
    return changed;
}

string engine::requireId(const Fields &fields) {
    return fieldToken(fields, "id");
}
