#include "common.hpp"
using namespace std;
namespace engine {

static bool only_keys(const Fields& fields, initializer_list<const char*> allowed) {
    for (const auto& entry : fields.data) {
        bool found = false;
        for (const char* key : allowed) {
            if (entry.first == key) { found = true; break; }
        }
        if (!found) return false;
    }
    return true;
}

static std::string require_id(const Fields& fields) {
    return normalize_id(fields.get("id"));
}

static bool as_int(const Fields& fields, const char* key, i64 low, i64 high, i64& value) {
    if (!decode_int(fields.get(key), value) || value < low || value > high) return false;
    return true;
}

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

Code OperationEngine::register_asset(const Fields& fields, std::vector<std::string>& lines) {
    if (!only_keys(fields, {"id", "kind", "palette", "complexity", "score", "status"})) return Code::BadArg;
    string id = require_id(fields);
    if (id.empty()) return Code::BadArg;
    Code code = Code::Ok;
    Asset asset = build_asset(id, fields, code);
    if (code != Code::Ok) return code;
    if (registry_.get(id) != nullptr) return Code::Conflict;
    journal_.record(id, false, nullptr);
    if (!registry_.add(asset)) return Code::Conflict;
    registry_.alerts += alert_weight(asset);
    lines.push_back("OK REGISTER id=" + id + " rev=" + to_string(asset.rev));
    return Code::Ok;
}

Code OperationEngine::update_asset(const Fields& fields, std::vector<std::string>& lines) {
    if (!only_keys(fields, {"id", "palette", "complexity", "score", "status"})) return Code::BadArg;
    string id = require_id(fields);
    if (id.empty() || fields.data.size() == 1) return Code::BadArg;
    const Asset* existing = registry_.get(id);
    if (existing == nullptr) return Code::NotFound;
    Code code = Code::Ok;
    Asset updated = apply_update(*existing, fields, code);
    if (code != Code::Ok) return code;
    journal_.record(id, true, existing);
    registry_.put(updated);
    registry_.alerts += alert_weight(updated);
    lines.push_back("OK UPDATE id=" + id + " rev=" + to_string(updated.rev));
    return Code::Ok;
}

Code OperationEngine::remove_asset(const Fields& fields, std::vector<std::string>& lines) {
    if (!only_keys(fields, {"id"})) return Code::BadArg;
    string id = require_id(fields);
    if (id.empty()) return Code::BadArg;
    const Asset* existing = registry_.get(id);
    if (existing == nullptr) return Code::NotFound;
    journal_.record(id, true, existing);
    registry_.remove(id);
    lines.push_back("OK REMOVE id=" + id);
    return Code::Ok;
}

Code OperationEngine::rollback_asset(const Fields& fields, std::vector<std::string>& lines) {
    if (!only_keys(fields, {"id", "steps"})) return Code::BadArg;
    string id = require_id(fields);
    if (id.empty()) return Code::BadArg;
    i64 steps = 1;
    if (fields.has("steps") && !as_int(fields, "steps", 1, 8, steps)) return Code::BadArg;
    if (!journal_.rollback(id, steps, registry_)) return Code::Empty;
    lines.push_back("OK ROLLBACK id=" + id + " steps=" + to_string(steps));
    return Code::Ok;
}

Code OperationEngine::inspect(const Fields& fields, Asset& result) const {
    if (!only_keys(fields, {"id"})) return Code::BadArg;
    string id = require_id(fields);
    if (id.empty()) return Code::BadArg;
    const Asset* existing = registry_.get(id);
    if (existing == nullptr) return Code::NotFound;
    result = *existing;
    return Code::Ok;
}

}  // namespace engine
