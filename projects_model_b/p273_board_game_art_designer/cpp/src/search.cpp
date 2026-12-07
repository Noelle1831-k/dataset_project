#include "common.hpp"
using namespace std;
namespace engine {

static bool allowed_keys(const Fields& fields, initializer_list<const char*> keys) {
    for (const auto& entry : fields.data) {
        bool found = false;
        for (const char* key : keys) if (entry.first == key) found = true;
        if (!found) return false;
    }
    return true;
}

static Code prepare(const Fields& fields, initializer_list<const char*> keys, string& kind, string& status) {
    if (!allowed_keys(fields, keys)) return Code::BadArg;
    if (fields.has("kind")) {
        kind = upper_copy(fields.get("kind"));
        if (!is_kind(kind)) return Code::BadArg;
    }
    if (fields.has("status")) {
        status = upper_copy(fields.get("status"));
        if (!is_status(status)) return Code::BadArg;
    }
    return Code::Ok;
}

static vector<Asset> select_assets(const vector<Asset>& assets, const string& kind,
                                   const string& status, i64 low, i64 high) {
    vector<Asset> chosen;
    for (const Asset& asset : assets) {
        if (!kind.empty() && asset.kind != kind) continue;
        if (!status.empty() && asset.status != status) continue;
        if (asset.score < low || asset.score > high) continue;
        chosen.push_back(asset);
    }
    return chosen;
}

Code filter_assets(const Registry& registry, const Fields& fields, vector<string>& lines) {
    string kind, status;
    Code code = prepare(fields, {"kind", "status", "min_score", "max_score", "sort", "order"}, kind, status);
    if (code != Code::Ok) return code;
    i64 low = 0, high = 1000;
    if (fields.has("min_score") && !decode_int(fields.get("min_score"), low)) return Code::BadArg;
    if (fields.has("max_score") && !decode_int(fields.get("max_score"), high)) return Code::BadArg;
    if (low < 0 || high > 1000 || low > high) return Code::BadArg;
    string sort_key = fields.has("sort") ? fields.get("sort") : "id";
    for (char& ch : sort_key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    string order = fields.has("order") ? fields.get("order") : "asc";
    for (char& ch : order) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if ((sort_key != "id" && sort_key != "score" && sort_key != "complexity") ||
        (order != "asc" && order != "desc")) return Code::BadArg;
    vector<Asset> chosen = select_assets(registry.all_assets(), kind, status, low, high);
    stable_sort(chosen.begin(), chosen.end(), [](const Asset& a, const Asset& b) { return a.id < b.id; });
    if (sort_key != "id") {
        stable_sort(chosen.begin(), chosen.end(), [&](const Asset& a, const Asset& b) {
            i64 left = sort_key == "score" ? a.score : a.complexity;
            i64 right = sort_key == "score" ? b.score : b.complexity;
            return order == "desc" ? left > right : left < right;
        });
    }
    lines.push_back("FILTER count=" + to_string(chosen.size()));
    for (const Asset& asset : chosen) lines.push_back(format_asset(asset));
    return Code::Ok;
}

Code make_leaderboard(const Registry& registry, const Fields& fields, vector<string>& lines) {
    string kind, status;
    Code code = prepare(fields, {"n", "kind", "status"}, kind, status);
    if (code != Code::Ok) return code;
    i64 n = 3;
    if (fields.has("n") && !decode_int(fields.get("n"), n)) return Code::BadArg;
    if (n < 1 || n > 20) return Code::BadArg;
    vector<Asset> chosen = select_assets(registry.all_assets(), kind, status, 0, 1000);
    stable_sort(chosen.begin(), chosen.end(), [](const Asset& a, const Asset& b) { return a.id < b.id; });
    stable_sort(chosen.begin(), chosen.end(), [](const Asset& a, const Asset& b) {
        return a.complexity > b.complexity;
    });
    stable_sort(chosen.begin(), chosen.end(), [](const Asset& a, const Asset& b) {
        return a.score > b.score;
    });
    if (static_cast<i64>(chosen.size()) > n) chosen.resize(static_cast<std::size_t>(n));
    lines.push_back("LEADERBOARD count=" + to_string(chosen.size()));
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        lines.push_back(format_rank(static_cast<i64>(i + 1), chosen[i]));
    }
    return Code::Ok;
}

}  // namespace engine
