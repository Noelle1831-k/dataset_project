#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool srch_less(const Folder& left, const Folder& right) {
    if (left.size != right.size) {
        return left.size > right.size;
    }
    if (left.files != right.files) {
        return left.files > right.files;
    }
    return left.fid < right.fid;
}

vector<Folder> srch_filter(const Registry& registry,
                           const map<string, string>& args, Status& status) {
    status = lex_require_keys(args, {}, {"parent", "min", "max"});
    if (status != Status::Ok) {
        return {};
    }
    string parent = "";
    bool has_parent = false;
    if (args.count("parent") != 0) {
        parent = args.at("parent");
        has_parent = true;
        if (parent != kRoot && !lex_valid_id(parent)) {
            status = Status::BadArg;
            return {};
        }
    }
    i64 lo = 0;
    i64 hi = 0;
    const string lo_text = args.count("min") != 0 ? args.at("min") : "0";
    const string hi_text = args.count("max") != 0 ? args.at("max") : to_string(kMaxSize);
    if (!lex_decode_int(lo_text, kMaxSize, lo) ||
        !lex_decode_int(hi_text, kMaxSize, hi) || lo > hi) {
        status = Status::BadArg;
        return {};
    }
    vector<Folder> rows = reg_entries(registry, has_parent ? &parent : nullptr);
    vector<Folder> kept;
    for (const Folder& folder : rows) {
        if (folder.size >= lo && folder.size <= hi) {
            kept.push_back(folder);
        }
    }
    sort(kept.begin(), kept.end(), srch_less);
    status = Status::Ok;
    return kept;
}

i64 srch_share_bp(i64 size, i64 total) {
    if (total == 0) {
        return 0;
    }
    const i64 whole = size / total;
    i64 remainder = size - whole * total;
    i64 share = whole * 10000;
    i64 place = 1000;
    for (int digit_index = 0; digit_index < 4; ++digit_index) {
        remainder *= 10;
        const i64 digit = remainder / total;
        share += digit * place;
        remainder -= digit * total;
        place /= 10;
    }
    return share;
}

vector<Ranked> srch_leaderboard(const Registry& registry,
                                const map<string, string>& args, i64& limit,
                                Status& status) {
    status = lex_require_keys(args, {}, {"k"});
    if (status != Status::Ok) {
        return {};
    }
    const string k_text = args.count("k") != 0 ? args.at("k") : "10";
    if (!lex_decode_int(k_text, 256, limit) || limit < 1) {
        status = Status::BadArg;
        return {};
    }
    const i64 total = reg_total_bytes(registry);
    vector<Folder> rows = reg_entries(registry, nullptr);
    sort(rows.begin(), rows.end(), srch_less);
    vector<Ranked> ranked;
    const std::size_t take = static_cast<std::size_t>(
        limit < static_cast<i64>(rows.size()) ? limit : static_cast<i64>(rows.size()));
    for (std::size_t i = 0; i < take; ++i) {
        Ranked entry;
        entry.rank = static_cast<i64>(i) + 1;
        entry.folder = rows[i];
        entry.share = srch_share_bp(rows[i].size, total);
        ranked.push_back(entry);
    }
    status = Status::Ok;
    return ranked;
}

}  // namespace engine
