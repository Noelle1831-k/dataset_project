#include "common.hpp"
using namespace std;
namespace engine {

static const char* KIND_NAMES[] = {"BOARD", "CARD", "TOKEN", "TILE", "DIE"};
static const char* STATUS_NAMES[] = {"DRAFT", "REVIEW", "APPROVED", "ARCHIVED"};

bool is_kind(const std::string& value) {
    for (const char* name : KIND_NAMES) {
        if (value == name) return true;
    }
    return false;
}

bool is_status(const std::string& value) {
    for (const char* name : STATUS_NAMES) {
        if (value == name) return true;
    }
    return false;
}

bool valid_transition(const std::string& from, const std::string& to) {
    if (from == to) return true;
    if (from == "DRAFT") return to == "REVIEW";
    if (from == "REVIEW") return to == "DRAFT" || to == "APPROVED";
    if (from == "APPROVED") return to == "ARCHIVED";
    return false;
}

static bool bounded(const std::string& raw, i64 low, i64 high, i64& out, Code& code) {
    if (!decode_int(raw, out) || out < low || out > high) {
        code = Code::BadArg;
        return false;
    }
    return true;
}

Asset build_asset(const std::string& id, const Fields& fields, Code& code) {
    Asset asset;
    code = Code::Ok;
    asset.id = id;
    asset.kind = upper_copy(fields.get("kind"));
    if (!is_kind(asset.kind)) { code = Code::BadArg; return asset; }
    if (!bounded(fields.get("palette"), 0, 255, asset.palette, code)) return asset;
    if (!bounded(fields.get("complexity"), 1, 100, asset.complexity, code)) return asset;
    if (!bounded(fields.get("score"), 0, 1000, asset.score, code)) return asset;
    asset.status = fields.has("status") ? upper_copy(fields.get("status")) : "DRAFT";
    if (!is_status(asset.status)) { code = Code::BadArg; return asset; }
    asset.rev = 1;
    return asset;
}

Asset apply_update(const Asset& asset, const Fields& fields, Code& code) {
    Asset updated = asset;
    code = Code::Ok;
    if (fields.has("kind")) { code = Code::BadArg; return updated; }
    if (fields.has("palette") && !bounded(fields.get("palette"), 0, 255, updated.palette, code)) return updated;
    if (fields.has("complexity") && !bounded(fields.get("complexity"), 1, 100, updated.complexity, code)) return updated;
    if (fields.has("score") && !bounded(fields.get("score"), 0, 1000, updated.score, code)) return updated;
    if (fields.has("status")) {
        string target = upper_copy(fields.get("status"));
        if (!is_status(target) || !valid_transition(asset.status, target)) {
            code = is_status(target) ? Code::State : Code::BadArg;
            return updated;
        }
        updated.status = target;
    }
    updated.rev = asset.rev + 1;
    return updated;
}

i64 alert_weight(const Asset& asset) {
    i64 total = 0;
    if (asset.score < 250) total += 1;
    if (asset.complexity >= 90) total += 1;
    return total;
}

}  // namespace engine
