#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct FilterOptions {
    bool has_cat = false;
    string cat;
    bool has_status = false;
    BudgetState state = BudgetState::Under;
    bool has_min = false;
    i64 minimum = 0;
    bool has_max = false;
    i64 maximum = 0;
    string sort = "id";
    bool descending = false;
    bool has_top = false;
    i64 top = 0;
};

bool parse_options(const vector<string> &tokens, FilterOptions &options, Status &status) {
    map<string, string> args;
    Status code = Status::Ok;
    status = Status::BadArg;
    if (!lex_parse_args(tokens, {"cat", "status", "min_usage", "max_usage",
                                 "sort", "order", "top"}, args, code)) {
        status = code;
        return false;
    }
    auto cat = args.find("cat");
    if (cat != args.end() && !lex_parse_category(cat->second, options.cat, code)) {
        return false;
    }
    options.has_cat = cat != args.end();
    auto status_it = args.find("status");
    if (status_it != args.end() && !status_it->second.empty()) {
        string upper = lex_upper(status_it->second);
        if (!dom_parse_state(upper, options.state)) {
            return false;
        }
        options.has_status = true;
    }
    auto minimum = args.find("min_usage");
    if (minimum != args.end() && !lex_parse_uint(minimum->second, kMaxUsage,
                                                  options.minimum, code)) {
        return false;
    }
    options.has_min = minimum != args.end();
    auto maximum = args.find("max_usage");
    if (maximum != args.end() && !lex_parse_uint(maximum->second, kMaxUsage,
                                                  options.maximum, code)) {
        return false;
    }
    options.has_max = maximum != args.end();
    auto sort = args.find("sort");
    if (sort != args.end()) {
        if (sort->second != "id" && sort->second != "usage" &&
                sort->second != "limit" && sort->second != "spent") {
            return false;
        }
        options.sort = sort->second;
    }
    auto order = args.find("order");
    if (order != args.end()) {
        if (order->second != "asc" && order->second != "desc") {
            return false;
        }
        options.descending = order->second == "desc";
    }
    auto top = args.find("top");
    if (top != args.end()) {
        if (!lex_parse_uint(top->second, 1000, options.top, code) ||
                options.top <= 0) {
            return false;
        }
        options.has_top = true;
    }
    if (options.has_min && options.has_max && options.minimum > options.maximum) {
        return false;
    }
    return true;
}

i64 sort_value(const Budget &budget, const string &key) {
    if (key == "usage") {
        return dom_usage_bp(budget);
    }
    if (key == "limit") {
        return budget.limit;
    }
    return budget.spent;
}
}  // namespace

Reply engine::srch_filter(Registry &registry, const vector<string> &tokens) {
    FilterOptions options;
    Status status = Status::BadArg;
    if (!parse_options(tokens, options, status)) {
        return error_reply(status);
    }
    vector<Budget *> rows;
    for (Budget *budget : reg_active(registry)) {
        i64 bp = dom_usage_bp(*budget);
        BudgetState state = dom_state_for(bp);
        if (options.has_cat && budget->category != options.cat) {
            continue;
        }
        if (options.has_status && state != options.state) {
            continue;
        }
        if (options.has_min && bp < options.minimum) {
            continue;
        }
        if (options.has_max && bp > options.maximum) {
            continue;
        }
        rows.push_back(budget);
    }
    i64 matched = static_cast<i64>(rows.size());
    if (options.sort == "id") {
        sort(rows.begin(), rows.end(), [&options](const Budget *left, const Budget *right) {
            return options.descending ? left->id > right->id : left->id < right->id;
        });
    } else {
        string key = options.sort;
        sort(rows.begin(), rows.end(), [&options, key](const Budget *left, const Budget *right) {
            i64 a = sort_value(*left, key);
            i64 b = sort_value(*right, key);
            if (a != b) {
                return options.descending ? a > b : a < b;
            }
            return left->id < right->id;
        });
    }
    vector<Budget *> page = rows;
    if (options.has_top && options.top < static_cast<i64>(page.size())) {
        page.resize(static_cast<size_t>(options.top));
    }
    Reply reply{true, {"OK FILTER count=" + to_string(matched) + " shown=" +
                       to_string(static_cast<i64>(page.size()))}};
    for (Budget *budget : page) {
        reply.lines.push_back(dom_format_row(*budget));
    }
    return reply;
}
