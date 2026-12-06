#include "app.hpp"

struct Filter {
    std::string plan;
    std::string field;
    std::string op;
    long long value;
};

static std::string parse_filter(const std::vector<std::string> &args, Filter &filter) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    if (args[0] != "*" && !valid_plan(args[0])) {
        return "ERR PLAN";
    }
    if (!valid_num_field(args[1])) {
        return "ERR FIELD";
    }
    if (!valid_op(args[2])) {
        return "ERR OP";
    }
    long long value = 0;
    if (!to_int(args[3], value)) {
        return "ERR ARGS";
    }
    filter.plan = args[0];
    filter.field = args[1];
    filter.op = args[2];
    filter.value = value;
    return "OK";
}

static std::vector<Patient> select_matches(const Store &store, const Filter &filter) {
    std::vector<Patient> hits;
    std::vector<Patient> all = store_records(store);
    for (size_t i = 0; i < all.size(); i++) {
        if (filter.plan != "*" && all[i].plan != filter.plan) {
            continue;
        }
        long long actual = field_value(all[i], filter.field);
        if (!compare_values(actual, filter.op, filter.value)) {
            continue;
        }
        hits.push_back(all[i]);
    }
    return hits;
}

std::string run_query(Store &store, const std::vector<std::string> &args) {
    Filter filter;
    std::string status = parse_filter(args, filter);
    if (status != "OK") {
        return status;
    }
    std::vector<Patient> hits = select_matches(store, filter);
    if (hits.empty()) {
        return "NONE";
    }
    std::string out;
    for (size_t i = 0; i < hits.size(); i++) {
        if (i > 0) {
            out += " ";
        }
        out += hits[i].id;
    }
    return out;
}

std::vector<Patient> scan_range(const Store &store, const std::string &field,
                                long long low, long long high) {
    std::vector<Patient> picked;
    std::vector<Patient> all = store_records(store);
    for (size_t i = 0; i < all.size(); i++) {
        long long actual = field_value(all[i], field);
        if (actual < low) {
            continue;
        }
        if (actual > high) {
            continue;
        }
        picked.push_back(all[i]);
    }
    return picked;
}

long long count_by_plan(const Store &store, const std::string &plan) {
    long long total = 0;
    std::vector<Patient> all = store_records(store);
    for (size_t i = 0; i < all.size(); i++) {
        if (plan == "*" || all[i].plan == plan) {
            total += 1;
        }
    }
    return total;
}
