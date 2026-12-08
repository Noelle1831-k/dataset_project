#include "common.hpp"

namespace engine {

using namespace std;

Status collect_criteria(const map<string, string> &fields, Criteria &out) {
    Criteria crit;
    auto blend = fields.find("blend");
    if (blend != fields.end()) {
        Status status = decode_mode("blend", blend->second, crit.blend);
        if (status != Status::Ok) {
            return status;
        }
        crit.has_blend = true;
    }
    auto tiling = fields.find("tiling");
    if (tiling != fields.end()) {
        Status status = decode_mode("tiling", tiling->second, crit.tiling);
        if (status != Status::Ok) {
            return status;
        }
        crit.has_tiling = true;
    }
    auto sort_key = fields.find("sort");
    if (sort_key != fields.end()) {
        string raw;
        Status status = decode_mode("sort", sort_key->second, raw);
        if (status != Status::Ok) {
            return status;
        }
        crit.sort = lower_ascii(raw);
    }
    auto order_key = fields.find("order");
    if (order_key != fields.end()) {
        string raw;
        Status status = decode_mode("order", order_key->second, raw);
        if (status != Status::Ok) {
            return status;
        }
        crit.order = lower_ascii(raw);
    }
    auto low = fields.find("min_contrast");
    if (low != fields.end()) {
        Status status = decode_int("min_contrast", low->second, crit.min_contrast);
        if (status != Status::Ok) {
            return status;
        }
        crit.has_min = true;
    }
    auto high = fields.find("max_contrast");
    if (high != fields.end()) {
        Status status = decode_int("max_contrast", high->second, crit.max_contrast);
        if (status != Status::Ok) {
            return status;
        }
        crit.has_max = true;
    }
    auto limit_key = fields.find("limit");
    if (limit_key != fields.end()) {
        Status status = decode_int("limit", limit_key->second, crit.limit);
        if (status != Status::Ok) {
            return status;
        }
    }
    if (crit.has_min && crit.has_max && crit.min_contrast > crit.max_contrast) {
        return Status::BadArg;
    }
    out = crit;
    return Status::Ok;
}

bool matches(const Texture &tex, const Criteria &crit) {
    if (crit.has_blend && tex.blend != crit.blend) {
        return false;
    }
    if (crit.has_tiling && tex.tiling != crit.tiling) {
        return false;
    }
    if (crit.has_min && tex.contrast < crit.min_contrast) {
        return false;
    }
    if (crit.has_max && tex.contrast > crit.max_contrast) {
        return false;
    }
    return true;
}

vector<Texture> sort_items(vector<Texture> items, const string &key, const string &order) {
    if (key == "id") {
        std::sort(items.begin(), items.end(), [](const Texture &a, const Texture &b) {
            return a.tid < b.tid;
        });
        if (order == "desc") {
            std::reverse(items.begin(), items.end());
        }
        return items;
    }
    bool descending = order == "desc";
    std::sort(items.begin(), items.end(), [&key, descending](const Texture &a, const Texture &b) {
        i64 left = a.value_of(key);
        i64 right = b.value_of(key);
        if (left != right) {
            return descending ? left > right : left < right;
        }
        return a.tid < b.tid;
    });
    return items;
}

vector<Texture> select(const Registry &reg, const Criteria &crit) {
    vector<Texture> filtered;
    for (const Texture &tex : reg.values()) {
        if (matches(tex, crit)) {
            filtered.push_back(tex);
        }
    }
    vector<Texture> ordered = sort_items(filtered, crit.sort, crit.order);
    if (crit.limit > 0 && static_cast<i64>(ordered.size()) > crit.limit) {
        ordered.resize(static_cast<size_t>(crit.limit));
    }
    return ordered;
}

vector<Texture> top_k(const Registry &reg, const string &key, i64 k) {
    vector<Texture> ordered = sort_items(reg.values(), key, "desc");
    if (k >= 0 && static_cast<i64>(ordered.size()) > k) {
        ordered.resize(static_cast<size_t>(k));
    }
    return ordered;
}

}  // namespace engine
