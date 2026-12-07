#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Outcome failure(const string& error) {
    return Outcome{false, {}, error};
}

Outcome success(vector<string> lines) {
    return Outcome{true, std::move(lines), ""};
}

string acknowledgement(const string& verb, const Asset& asset, const Registry& registry) {
    return verb + " id=" + asset.asset_id + " risk=" + to_string(riskOf(asset)) +
           " status=" + statusOf(asset) + " alerts=" + to_string(alertCount(registry));
}

}  // namespace

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

const Registry& OperationEngine::registry() const {
    return registry_;
}

Outcome OperationEngine::registerAsset(const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"id", "kind", "criticality", "exposure", "threat"});
    if (!error.empty()) {
        return failure(error);
    }
    error = requireKeys(pairs, {"id", "kind", "criticality", "exposure"});
    if (!error.empty()) {
        return failure(error);
    }
    ParseText id = parseIdValue(pairs.at("id"));
    if (!id.ok) {
        return failure(id.error);
    }
    string kind = normalizeKind(pairs.at("kind"));
    if (kind.empty()) {
        return failure("VALUE");
    }
    ParseInt criticality = parseBounded(pairs, "criticality", 1, 5, false, 0);
    if (!criticality.ok) {
        return failure(criticality.error);
    }
    ParseInt exposure = parseBounded(pairs, "exposure", 0, 10000, false, 0);
    if (!exposure.ok) {
        return failure(exposure.error);
    }
    ParseInt threat = parseBounded(pairs, "threat", 0, 100, true, 0);
    if (!threat.ok) {
        return failure(threat.error);
    }
    if (registry_.contains(id.value)) {
        return failure("DUP");
    }
    Asset asset = createAsset(id.value, kind, criticality.value, exposure.value, threat.value);
    if (asset.asset_id.empty()) {
        return failure("VALUE");
    }
    journal_.record("REGISTER", id.value, false, Asset{});
    registry_.put(asset);
    return success({acknowledgement("REGISTERED", asset, registry_)});
}

Outcome OperationEngine::updateAsset(const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"id", "kind", "criticality", "exposure", "threat"});
    if (!error.empty()) {
        return failure(error);
    }
    error = requireKeys(pairs, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    bool mutating = pairs.count("kind") > 0 || pairs.count("criticality") > 0 ||
                    pairs.count("exposure") > 0 || pairs.count("threat") > 0;
    if (!mutating) {
        return failure("ARG");
    }
    ParseText id = parseIdValue(pairs.at("id"));
    if (!id.ok) {
        return failure(id.error);
    }
    const Asset* found = registry_.get(id.value);
    if (found == nullptr) {
        return failure("NOTFOUND");
    }
    Asset next = *found;
    if (pairs.count("kind") > 0) {
        next.kind = normalizeKind(pairs.at("kind"));
        if (next.kind.empty()) {
            return failure("VALUE");
        }
    }
    if (pairs.count("criticality") > 0) {
        ParseInt value = parseBounded(pairs, "criticality", 1, 5, false, 0);
        if (!value.ok) {
            return failure(value.error);
        }
        next.criticality = value.value;
    }
    if (pairs.count("exposure") > 0) {
        ParseInt value = parseBounded(pairs, "exposure", 0, 10000, false, 0);
        if (!value.ok) {
            return failure(value.error);
        }
        next.exposure = value.value;
    }
    if (pairs.count("threat") > 0) {
        ParseInt value = parseBounded(pairs, "threat", 0, 100, false, 0);
        if (!value.ok) {
            return failure(value.error);
        }
        next.threat = value.value;
    }
    if (!invariantOk(next)) {
        return failure("VALUE");
    }
    journal_.record("UPDATE", id.value, true, *found);
    registry_.put(next);
    return success({acknowledgement("UPDATED", next, registry_)});
}

Outcome OperationEngine::removeAsset(const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    error = requireKeys(pairs, {"id"});
    if (!error.empty()) {
        return failure(error);
    }
    ParseText id = parseIdValue(pairs.at("id"));
    if (!id.ok) {
        return failure(id.error);
    }
    const Asset* found = registry_.get(id.value);
    if (found == nullptr) {
        return failure("NOTFOUND");
    }
    journal_.record("REMOVE", id.value, true, *found);
    registry_.remove(id.value);
    return success({"REMOVED id=" + id.value + " alerts=" + to_string(alertCount(registry_))});
}

Outcome OperationEngine::rollback(const KeyMap& pairs) {
    string error = rejectUnknown(pairs, {"n"});
    if (!error.empty()) {
        return failure(error);
    }
    ParseInt steps = parseBounded(pairs, "n", 1, 1000000, true, 1);
    if (!steps.ok) {
        return failure(steps.error);
    }
    if (journal_.empty()) {
        return failure("EMPTY");
    }
    i64 replayed = 0;
    JournalEntry entry;
    while (replayed < steps.value && journal_.pop(entry)) {
        if (entry.has_before) {
            registry_.put(entry.before);
        } else {
            registry_.remove(entry.asset_id);
        }
        replayed += 1;
    }
    return success({"ROLLED_BACK n=" + to_string(replayed) +
                    " remaining=" + to_string(journal_.size())});
}
