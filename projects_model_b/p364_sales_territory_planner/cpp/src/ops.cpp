#include "common.hpp"
using namespace std;
using namespace engine;

string OperationEngine::statusLine(const string &verb, const string &id) {
    const Territory entity = registry_.get(id);
    const i64 score = territoryScore(entity);
    return "OK " + verb + " ID=" + id + " SCORE=" + to_string(score)
        + " COVERAGE=" + coverageLabel(score);
}

string OperationEngine::registerTerritory(const PairTable &pairs) {
    for (const string &key : {"id", "region", "segment", "product", "quota", "rep"}) {
        if (!pairs.has(key)) throw ProtocolError("ARG");
    }
    const string id = normalizeCode(pairs.get("id", ""));
    const string region = normalizeCode(pairs.get("region", ""));
    const string segment = normalizeCode(pairs.get("segment", ""));
    const string product = normalizeCode(pairs.get("product", ""));
    const string rep = normalizeRep(pairs.get("rep", ""));
    const i64 quota = parseIntArg(pairs.get("quota", ""), 0, 1000000000LL);
    const i64 revenue = parseIntArg(pairs.get("revenue", "0"), 0, 1000000000LL);
    const i64 customers = parseIntArg(pairs.get("customers", "0"), 0, 1000000000LL);
    const i64 share = parseIntArg(pairs.get("share", "0"), 0, 10000);
    if (registry_.has(id)) throw ProtocolError("DUP");
    const Territory entity = makeTerritory(id, region, segment, product, quota,
                                           rep, revenue, customers, share);
    journal_.record(registry_, "REGISTER", id);
    registry_.add(entity);
    return statusLine("REGISTER", id);
}

string OperationEngine::updateTerritory(const PairTable &pairs) {
    if (!pairs.has("id")) throw ProtocolError("ARG");
    const string id = normalizeCode(pairs.get("id", ""));
    Territory entity = registry_.get(id);
    NumericUpdates updates;
    bool changed = false;
    for (const auto &item : pairs.values) {
        const string &key = item.first;
        if (key == "id") continue;
        changed = true;
        if (key == "quota") {
            updates.hasQuota = true;
            updates.quota = parseIntArg(item.second, 0, 1000000000LL);
        } else if (key == "revenue") {
            updates.hasRevenue = true;
            updates.revenue = parseIntArg(item.second, 0, 1000000000LL);
        } else if (key == "customers") {
            updates.hasCustomers = true;
            updates.customers = parseIntArg(item.second, 0, 1000000000LL);
        } else if (key == "share") {
            updates.hasShare = true;
            updates.share = parseIntArg(item.second, 0, 10000);
        } else if (key == "rep") {
            updates.hasRep = true;
            updates.rep = normalizeRep(item.second);
        }
    }
    if (!changed) throw ProtocolError("ARG");
    const Territory next = applyUpdates(entity, updates);
    journal_.record(registry_, "UPDATE", id);
    registry_.replace(next);
    return statusLine("UPDATE", id);
}

string OperationEngine::removeTerritory(const PairTable &pairs) {
    if (pairs.values.size() != 1 || !pairs.has("id")) throw ProtocolError("ARG");
    const string id = normalizeCode(pairs.get("id", ""));
    registry_.get(id);
    journal_.record(registry_, "REMOVE", id);
    registry_.remove(id);
    return "OK REMOVE ID=" + id;
}

string OperationEngine::rollback(const PairTable &pairs) {
    const i64 steps = parseIntArg(pairs.get("n", "1"), 1, 1000);
    if (!journal_.undo(registry_, steps)) throw ProtocolError("EMPTY");
    return "OK ROLLBACK N=" + to_string(steps);
}

size_t OperationEngine::historyDepth() const {
    return journal_.depth();
}

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}
