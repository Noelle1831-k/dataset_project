#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> search_fail(const string &code) {
    return vector<string>{"ERR " + code};
}
}  // namespace

Status engine::parse_criteria(const map<string, string> &pairs,
                              Criteria &criteria) {
    string code;
    if (check_schema(pairs, {}, {"r", "mode", "status", "min_total",
        "max_total", "sort", "limit"}, code) != Status::Ok) {
        return Status::BadArg;
    }
    auto optional = [&](const string &key) {
        return pairs.find(key) != pairs.end();
    };
    if (optional("r")) {
        StrResult decoded = decode_id(pairs.at("r"));
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.has_rid = true;
        criteria.rid = decoded.value;
    }
    if (optional("mode")) {
        StrResult decoded = decode_enum(pairs.at("mode"), {"delivery", "pickup"});
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.has_mode = true;
        criteria.mode = decoded.value;
    }
    if (optional("status")) {
        StrResult decoded = decode_enum(pairs.at("status"),
            {"DRAFT", "SCHEDULED", "CONFIRMED", "CANCELLED"});
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.has_status = true;
        criteria.status = decoded.value;
    }
    if (optional("min_total")) {
        IntResult decoded = decode_int(pairs.at("min_total"), 0, 100000000);
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.min_total = decoded.value;
    }
    if (optional("max_total")) {
        IntResult decoded = decode_int(pairs.at("max_total"), 0, 100000000);
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.max_total = decoded.value;
    }
    if (optional("sort")) {
        StrResult decoded = decode_enum(pairs.at("sort"),
            {"total", "eta", "id"});
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.sort = decoded.value;
    }
    if (optional("limit")) {
        IntResult decoded = decode_int(pairs.at("limit"), 1, 50);
        if (decoded.status != Status::Ok) {
            return Status::BadArg;
        }
        criteria.limit = decoded.value;
    }
    return criteria.min_total > criteria.max_total ? Status::BadArg : Status::Ok;
}

bool engine::menu_predicate(const Menu &menu, const Criteria &criteria) {
    if (criteria.has_rid && menu.rid != criteria.rid) {
        return false;
    }
    if (criteria.has_mode && menu.mode != criteria.mode) {
        return false;
    }
    if (criteria.has_status && menu.status != criteria.status) {
        return false;
    }
    return menu.total_cents >= criteria.min_total
        && menu.total_cents <= criteria.max_total;
}

bool engine::menu_less(const Menu &left, const Menu &right,
                       const string &sort) {
    if (sort == "total" && left.total_cents != right.total_cents) {
        return left.total_cents < right.total_cents;
    }
    if (sort == "eta" && left.eta_min != right.eta_min) {
        return left.eta_min < right.eta_min;
    }
    return left.mid < right.mid;
}

vector<string> engine::search_command(
    const Repository &repository, const map<string, string> &pairs) {
    Criteria criteria;
    if (parse_criteria(pairs, criteria) != Status::Ok) {
        return search_fail("ARG");
    }
    vector<Menu> matched;
    for (const Menu &menu : repository.all_menus()) {
        if (menu_predicate(menu, criteria)) {
            matched.push_back(menu);
        }
    }
    sort(matched.begin(), matched.end(), [&](const Menu &left, const Menu &right) {
        return menu_less(left, right, criteria.sort);
    });
    size_t shown_count = min(matched.size(), static_cast<size_t>(criteria.limit));
    vector<string> lines{"OK SEARCH matched=" + to_string(matched.size())
        + " shown=" + to_string(shown_count)};
    for (size_t index = 0; index < shown_count; ++index) {
        const Menu &menu = matched[index];
        lines.push_back("ROW m=" + menu.mid + " r=" + menu.rid
            + " total_cents=" + to_string(menu.total_cents)
            + " eta_min=" + to_string(menu.eta_min)
            + " status=" + menu.status);
    }
    return lines;
}
