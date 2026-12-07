#include "common.hpp"

namespace engine {

namespace {

std::string lower_copy(const std::string &value) {
    std::string result = value;
    for (char &c : result) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return result;
}

bool matches(const Archive &archive, const FilterCriteria &criteria) {
    if (criteria.mode != "ALL" && archive.mode != criteria.mode) {
        return false;
    }
    if (archive.size < criteria.low || archive.size > criteria.high) {
        return false;
    }
    if (criteria.has_target && archive.target.find(criteria.target) ==
            std::string::npos) {
        return false;
    }
    return true;
}

i64 primary_key(const Archive &archive, const std::string &field) {
    if (field == "size") {
        return archive.size;
    }
    if (field == "ratio") {
        return archive.ratio;
    }
    return 0;
}

}  // namespace

FilterCriteria parse_filter(const Args &args) {
    check_keys(args, {"mode", "min", "max", "target", "sort", "dir", "topk"});
    FilterCriteria criteria;
    if (has_key(args, "mode")) {
        criteria.mode = args.at("mode");
        for (char &c : criteria.mode) {
            if (c >= 'a' && c <= 'z') {
                c = static_cast<char>(c - 'a' + 'A');
            }
        }
        if (criteria.mode != "ALL" && criteria.mode != "FULL" &&
            criteria.mode != "INCR") {
            throw CliError("BAD_ARG");
        }
    }
    if (has_key(args, "min")) {
        criteria.low = decode_bounded(args.at("min"), 0, SIZE_MAX_MB);
    }
    if (has_key(args, "max")) {
        criteria.high = decode_bounded(args.at("max"), 0, SIZE_MAX_MB);
    }
    if (criteria.low > criteria.high) {
        throw CliError("RANGE");
    }
    if (has_key(args, "target")) {
        criteria.has_target = true;
        criteria.target = args.at("target");
    }
    if (has_key(args, "sort")) {
        criteria.sort = lower_copy(args.at("sort"));
        if (criteria.sort != "id" && criteria.sort != "size" &&
            criteria.sort != "ratio") {
            throw CliError("BAD_SORT");
        }
    }
    if (has_key(args, "dir")) {
        criteria.dir = lower_copy(args.at("dir"));
        if (criteria.dir != "asc" && criteria.dir != "desc") {
            throw CliError("BAD_ARG");
        }
    }
    if (has_key(args, "topk")) {
        criteria.has_topk = true;
        criteria.topk = decode_bounded(args.at("topk"), 0, TOPK_MAX);
    }
    return criteria;
}

std::vector<Archive> order_rows(const std::vector<Archive> &rows,
                                const std::string &field,
                                const std::string &dir) {
    std::vector<Archive> ordered = rows;
    const bool descending = dir == "desc";
    std::sort(ordered.begin(), ordered.end(),
              [&field, descending](const Archive &left, const Archive &right) {
        bool by_text = field == "id";
        if (!by_text) {
            i64 a = primary_key(left, field);
            i64 b = primary_key(right, field);
            if (a != b) {
                return descending ? a > b : a < b;
            }
        } else if (left.ident != right.ident) {
            return descending ? left.ident > right.ident : left.ident < right.ident;
        }
        return left.ident < right.ident;
    });
    return ordered;
}

std::vector<Archive> select_rows(const std::vector<Archive> &items,
                                 const FilterCriteria &criteria) {
    std::vector<Archive> rows;
    for (const Archive &archive : items) {
        if (matches(archive, criteria)) {
            rows.push_back(archive);
        }
    }
    rows = order_rows(rows, criteria.sort, criteria.dir);
    if (criteria.has_topk && static_cast<i64>(rows.size()) > criteria.topk) {
        rows.resize(static_cast<std::size_t>(criteria.topk));
    }
    return rows;
}

}  // namespace engine
