#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool less_with_mode(const Arrow &a, const Arrow &b, const string &mode) {
    if (mode == "x" && a.x != b.x) {
        return a.x < b.x;
    }
    if (mode == "y" && a.y != b.y) {
        return a.y < b.y;
    }
    if (mode == "dir" && a.dir != b.dir) {
        return a.dir < b.dir;
    }
    return a.ident < b.ident;
}

bool is_sort_mode(const string &mode) {
    return mode == "id" || mode == "x" || mode == "y" || mode == "dir";
}

void fail_report(Report &report, Status st) {
    report.status = st;
    report.lines.clear();
}

}  // namespace

Report engine::op_query(const Registry &reg, const Pairs &pairs) {
    Report report;
    if (!reg.active) {
        fail_report(report, Status::NoLevel);
        return report;
    }
    if (reject_unknown(pairs, {"dir", "x", "y", "sort", "limit"})) {
        fail_report(report, Status::BadArg);
        return report;
    }
    const string *raw_dir = lookup(pairs, "dir");
    if (raw_dir != nullptr && *raw_dir != "ALL" && dir_index(*raw_dir) < 0) {
        fail_report(report, Status::BadArg);
        return report;
    }
    string mode = "id";
    const string *raw_mode = lookup(pairs, "sort");
    if (raw_mode != nullptr) {
        mode = *raw_mode;
    }
    if (!is_sort_mode(mode)) {
        fail_report(report, Status::BadArg);
        return report;
    }
    bool has_x = false;
    bool has_y = false;
    int filter_x = 0;
    int filter_y = 0;
    i64 limit = 64;
    for (const string &key : {"x", "y"}) {
        const string *raw = lookup(pairs, key);
        if (raw == nullptr) {
            continue;
        }
        i64 value = 0;
        if (!decode_int(*raw, value)) {
            fail_report(report, Status::BadType);
            return report;
        }
        if (!reg.in_bounds(static_cast<int>(value), 0)) {
            fail_report(report, Status::Range);
            return report;
        }
        if (key == "x") {
            has_x = true;
            filter_x = static_cast<int>(value);
        } else {
            has_y = true;
            filter_y = static_cast<int>(value);
        }
    }
    const string *raw_limit = lookup(pairs, "limit");
    if (raw_limit != nullptr) {
        if (!decode_int(*raw_limit, limit)) {
            fail_report(report, Status::BadType);
            return report;
        }
        if (limit < 0 || limit > 64) {
            fail_report(report, Status::Range);
            return report;
        }
    }
    int wanted = (raw_dir != nullptr && *raw_dir != "ALL") ? dir_index(*raw_dir) : -1;
    vector<Arrow> rows;
    for (const auto &entry : reg.arrows) {
        const Arrow &arrow = entry.second;
        if (wanted >= 0 && arrow.dir != wanted) {
            continue;
        }
        if (has_x && arrow.x != filter_x) {
            continue;
        }
        if (has_y && arrow.y != filter_y) {
            continue;
        }
        rows.push_back(arrow);
    }
    sort(rows.begin(), rows.end(), [&mode](const Arrow &a, const Arrow &b) {
        return less_with_mode(a, b, mode);
    });
    int shown = 0;
    for (const Arrow &arrow : rows) {
        if (static_cast<i64>(shown) >= limit) {
            break;
        }
        char buf[192];
        std::snprintf(buf, sizeof(buf), "ARROW id=%s x=%d y=%d dir=%s", arrow.ident.c_str(),
                      arrow.x, arrow.y, dir_name(arrow.dir).c_str());
        report.lines.push_back(string(buf));
        shown += 1;
    }
    char tail[96];
    std::snprintf(tail, sizeof(tail), "QUERY count=%d shown=%d", static_cast<int>(rows.size()), shown);
    report.lines.push_back(string(tail));
    report.status = Status::Ok;
    return report;
}

Report engine::op_rank(const Registry &reg, const Pairs &pairs) {
    Report report;
    if (!reg.active) {
        fail_report(report, Status::NoLevel);
        return report;
    }
    if (reject_unknown(pairs, {"k"})) {
        fail_report(report, Status::BadArg);
        return report;
    }
    i64 k = 5;
    const string *raw_k = lookup(pairs, "k");
    if (raw_k != nullptr) {
        if (!decode_int(*raw_k, k)) {
            fail_report(report, Status::BadType);
            return report;
        }
        if (k < 1 || k > 64) {
            fail_report(report, Status::Range);
            return report;
        }
    }
    vector<pair<int, string>> ranked;
    for (const auto &entry : reg.arrows) {
        ranked.push_back(make_pair(manhattan(entry.second.x, entry.second.y, reg.gx, reg.gy),
                                   entry.second.ident));
    }
    sort(ranked.begin(), ranked.end());
    int shown = 0;
    for (const auto &row : ranked) {
        if (static_cast<i64>(shown) >= k) {
            break;
        }
        char buf[160];
        std::snprintf(buf, sizeof(buf), "RANK i=%d id=%s dist=%d", shown + 1, row.second.c_str(), row.first);
        report.lines.push_back(string(buf));
        shown += 1;
    }
    char tail[96];
    std::snprintf(tail, sizeof(tail), "RANK_TOTAL shown=%d total=%d", shown, static_cast<int>(ranked.size()));
    report.lines.push_back(string(tail));
    report.status = Status::Ok;
    return report;
}
