#include "common.hpp"

namespace engine {

OpResult OpResult::fail(const string &reason) {
    OpResult result;
    result.ok = false;
    result.code = reason;
    return result;
}

OpResult OpResult::output(vector<string> out) {
    OpResult result;
    result.ok = true;
    result.lines = out;
    return result;
}

bool extra_keys(const Fields &fields, std::initializer_list<const char *> allowed) {
    for (const auto &pair : fields.kv) {
        bool known = false;
        for (const char *name : allowed) {
            if (pair.first == name) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

Engine::Engine(Registry *reg, Journal *jrn) : registry(reg), journal(jrn) {
    journal->registry = registry;
}

OpResult Engine::do_register(const Fields &fields) {
    if (extra_keys(fields, {"id", "host", "crit"})) {
        return OpResult::fail("SYNTAX");
    }
    string asset_id;
    string host;
    if (!decode_word(fields.get("id"), 64, asset_id) || !decode_word(fields.get("host"), 64, host)) {
        return OpResult::fail("ARG");
    }
    i64 crit = 50;
    if (fields.has("crit") && !decode_int(fields.get("crit"), crit)) {
        return OpResult::fail("ARG");
    }
    if (!in_range(crit, 0, 100)) {
        return OpResult::fail("RANGE");
    }
    if (registry->find(asset_id) != nullptr) {
        return OpResult::fail("DUPLICATE");
    }
    Asset asset;
    asset.id = asset_id;
    asset.host = host;
    asset.crit = crit;
    registry->add(asset);
    journal->record_register(asset_id);
    return OpResult::output({"OK asset=" + asset_id + " crit=" + std::to_string(crit)});
}

OpResult Engine::do_finding(const Fields &fields) {
    if (extra_keys(fields, {"asset", "cve", "sev", "cvss"})) {
        return OpResult::fail("SYNTAX");
    }
    string asset_id;
    string cve;
    string sev;
    vector<string> choices{"LOW", "MED", "HIGH", "CRIT"};
    if (!decode_word(fields.get("asset"), 64, asset_id) || !decode_word(fields.get("cve"), 32, cve) ||
        !decode_upper(fields.get("sev"), choices, sev)) {
        return OpResult::fail("ARG");
    }
    i64 cvss = 0;
    if (!decode_int(fields.get("cvss"), cvss)) {
        return OpResult::fail("ARG");
    }
    if (!in_range(cvss, 0, 100)) {
        return OpResult::fail("RANGE");
    }
    Asset *asset = registry->find(asset_id);
    if (asset == nullptr) {
        return OpResult::fail("NOT_FOUND");
    }
    if (asset->findings.find(cve) != asset->findings.end()) {
        return OpResult::fail("DUPLICATE");
    }
    if (registry->count_findings() >= MAX_FINDINGS) {
        return OpResult::fail("FULL");
    }
    Finding row;
    row.asset_id = asset_id;
    row.cve = cve;
    row.sev = sev;
    row.cvss = cvss;
    row.open = true;
    asset->findings[cve] = row;
    journal->record_finding(asset_id, cve);
    return OpResult::output({"OK finding=" + cve + " risk=" + std::to_string(row.risk())});
}

OpResult Engine::do_patch(const Fields &fields) {
    if (extra_keys(fields, {"asset", "cve"})) {
        return OpResult::fail("SYNTAX");
    }
    string asset_id;
    string cve;
    if (!decode_word(fields.get("asset"), 64, asset_id) || !decode_word(fields.get("cve"), 32, cve)) {
        return OpResult::fail("ARG");
    }
    Asset *asset = registry->find(asset_id);
    if (asset == nullptr) {
        return OpResult::fail("NOT_FOUND");
    }
    auto it = asset->findings.find(cve);
    if (it == asset->findings.end()) {
        return OpResult::fail("NOT_FOUND");
    }
    if (!it->second.open) {
        return OpResult::fail("STATE");
    }
    it->second.open = false;
    journal->record_patch(asset_id, cve);
    return OpResult::output({"OK closed=" + cve});
}

}  // namespace engine
