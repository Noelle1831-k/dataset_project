#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::registerDataset(const Params &params) {
    rejectUnknown(params, {"id", "name", "group"});
    requireKeys(params, {"id", "name"});
    string ident = decodeId(params.at("id"));
    string name = decodeLabel(params.at("name"));
    string group = params.count("group") != 0 ? decodeLabel(params.at("group")) : DEFAULT_GROUP;
    if (registry_.get(ident) != nullptr) {
        throw ProtocolError("EXISTS");
    }
    journal_.record("REGISTER " + ident, registry_);
    registry_.add(buildDataset(ident, name, group));
    return "OK REGISTER id=" + ident + " name=" + name + " group=" + group;
}

string OperationEngine::updateDataset(const Params &params) {
    rejectUnknown(params, {"id", "add", "index", "value"});
    requireKeys(params, {"id"});
    string ident = decodeId(params.at("id"));
    Dataset *dataset = registry_.get(ident);
    if (dataset == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    bool hasAdd = params.count("add") != 0;
    bool hasIndex = params.count("index") != 0;
    bool hasValue = params.count("value") != 0;
    if (hasAdd && !hasIndex && !hasValue) {
        optional<i64> value = decodeValue(params.at("add"));
        if (static_cast<i64>(dataset->values.size()) >= MAX_SAMPLES) {
            throw ProtocolError("LIMIT");
        }
        journal_.record("UPDATE " + ident, registry_);
        applyAppend(*dataset, value);
    } else if (hasIndex && hasValue && !hasAdd) {
        i64 index = decodeInt64(params.at("index"), "index", 1, MAX_SAMPLES);
        optional<i64> value = decodeValue(params.at("value"));
        if (index > static_cast<i64>(dataset->values.size())) {
            throw ProtocolError("NOT_FOUND");
        }
        journal_.record("UPDATE " + ident, registry_);
        applyReplace(*dataset, index, value);
    } else {
        throw ProtocolError("BAD_ARG");
    }
    i64 present = 0;
    for (const optional<i64> &value : dataset->values) {
        if (value.has_value()) {
            present += 1;
        }
    }
    return "OK UPDATE id=" + ident + " count=" + to_string(dataset->values.size())
        + " present=" + to_string(present);
}

string OperationEngine::removeDataset(const Params &params) {
    rejectUnknown(params, {"id"});
    requireKeys(params, {"id"});
    string ident = decodeId(params.at("id"));
    if (registry_.get(ident) == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    journal_.record("REMOVE " + ident, registry_);
    registry_.remove(ident);
    return "OK REMOVE id=" + ident;
}

string OperationEngine::rollback(const Params &params) {
    rejectUnknown(params, {"steps"});
    requireKeys(params, {"steps"});
    i64 steps = decodeInt64(params.at("steps"), "steps", 1, 2500);
    i64 restored = journal_.undo(steps, registry_);
    return "OK ROLLBACK steps=" + to_string(steps) + " restored=" + to_string(restored);
}
