#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> &engine::categories() {
    static const vector<string> values = {"WEAPON", "ARMOR", "POTION",
                                          "MATERIAL", "QUEST", "MISC"};
    return values;
}

const vector<string> &engine::statuses() {
    static const vector<string> values = {"ACTIVE", "EXPIRED"};
    return values;
}

const vector<string> &engine::sortKeys() {
    static const vector<string> values = {"value", "qty", "total"};
    return values;
}

i64 engine::itemTotal(const Item &item) {
    return item.qty * item.value;
}

string engine::statusOf(const Item &item, i64 clock) {
    if (item.expires != 0 && item.expires <= clock) return "EXPIRED";
    return "ACTIVE";
}

string engine::describeItem(const Item &item, i64 clock) {
    string line = "id=" + item.id;
    line += " cat=" + item.category;
    line += " qty=" + to_string(item.qty);
    line += " value=" + to_string(item.value);
    line += " expires=" + to_string(item.expires);
    line += " status=" + statusOf(item, clock);
    return line;
}

Item engine::buildItem(const Pairs &pairs, i64 seq) {
    pairs.require({"id", "cat", "qty", "value"});
    pairs.rejectOthers({"id", "cat", "qty", "value", "expires"});
    Item item;
    item.id = decodeId(pairs.value("id"));
    item.category = decodeEnum(pairs.value("cat"), categories());
    item.qty = decodeInt(pairs.value("qty"), kQtyMin, kQtyMax);
    item.value = decodeInt(pairs.value("value"), kValueMin, kValueMax);
    if (pairs.has("expires")) {
        item.expires = decodeInt(pairs.value("expires"), 0, kExpiresMax);
    }
    item.seq = seq;
    return item;
}

map<string, i64> engine::validatePatch(const Pairs &pairs) {
    if (!pairs.has("id")) throw ProtocolError{Code::Syntax};
    pairs.rejectOthers({"id", "qty", "value", "expires"});
    map<string, i64> patch;
    if (pairs.has("qty")) {
        patch["qty"] = decodeInt(pairs.value("qty"), kQtyMin, kQtyMax);
    }
    if (pairs.has("value")) {
        patch["value"] = decodeInt(pairs.value("value"), kValueMin, kValueMax);
    }
    if (pairs.has("expires")) {
        patch["expires"] = decodeInt(pairs.value("expires"), 0, kExpiresMax);
    }
    if (patch.empty()) throw ProtocolError{Code::Syntax};
    return patch;
}
