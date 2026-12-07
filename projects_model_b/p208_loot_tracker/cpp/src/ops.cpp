#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::OperationEngine::doRegister(const Pairs &pairs) {
    Item item = buildItem(pairs, registry_.nextSequence());
    if (registry_.has(item.id)) throw ProtocolError{Code::DupId};
    if (registry_.size() >= kCapacity) throw ProtocolError{Code::Capacity};
    registry_.insert(item);
    journal_.recordCreate(item);
    return {"OK REGISTER id=" + item.id + " total=" + to_string(registry_.size())};
}

vector<string> engine::OperationEngine::doUpdate(const Pairs &pairs) {
    map<string, i64> patch = validatePatch(pairs);
    string id = decodeId(pairs.value("id"));
    const Item *current = registry_.get(id);
    if (current == nullptr) throw ProtocolError{Code::NotFound};
    Item fresh = *current;
    for (const auto &entry : patch) {
        if (entry.first == "qty") fresh.qty = entry.second;
        else if (entry.first == "value") fresh.value = entry.second;
        else fresh.expires = entry.second;
    }
    journal_.recordUpdate(id, *current);
    registry_.insert(fresh);
    return {"OK UPDATE id=" + id + " qty=" + to_string(fresh.qty) +
            " value=" + to_string(fresh.value) +
            " expires=" + to_string(fresh.expires)};
}

vector<string> engine::OperationEngine::doRemove(const Pairs &pairs) {
    pairs.require({"id"});
    pairs.rejectOthers({"id"});
    string id = decodeId(pairs.value("id"));
    const Item *current = registry_.get(id);
    if (current == nullptr) throw ProtocolError{Code::NotFound};
    journal_.recordRemove(*current);
    registry_.remove(id);
    return {"OK REMOVE id=" + id + " total=" + to_string(registry_.size())};
}

vector<string> engine::OperationEngine::doTick(const Pairs &pairs) {
    pairs.require({"n"});
    pairs.rejectOthers({"n"});
    i64 step = decodeInt(pairs.value("n"), 0, kClockMax);
    if (clock_ + step > kClockMax) throw ProtocolError{Code::BadArg};
    clock_ += step;
    return {"OK TICK now=" + to_string(clock_)};
}

vector<string> engine::OperationEngine::doRollback(const Pairs &pairs) {
    pairs.require({"n"});
    pairs.rejectOthers({"n"});
    i64 count = decodeInt(pairs.value("n"), 1, kCapacity);
    i64 applied = journalReplay(journal_, registry_, count);
    return {"OK ROLLBACK n=" + to_string(applied) +
            " total=" + to_string(registry_.size())};
}

namespace engine {

vector<string> runOperation(OperationEngine &engine, const string &word,
                            const Pairs &pairs) {
    if (word == "REGISTER") return engine.doRegister(pairs);
    if (word == "UPDATE") return engine.doUpdate(pairs);
    if (word == "REMOVE") return engine.doRemove(pairs);
    if (word == "TICK") return engine.doTick(pairs);
    if (word == "ROLLBACK") return engine.doRollback(pairs);
    throw ProtocolError{Code::UnknownCmd};
}

}  // namespace engine
