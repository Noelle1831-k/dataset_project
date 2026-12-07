#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Ranked {
    const Employee *employee;
    i64 load;
    i64 value;
};

i64 metric_value(const Employee &employee, i64 load, const string &metric) {
    i64 util = utilization(load, employee.capacity);
    if (metric == "load") return load;
    if (metric == "util") return util;
    return employee.skill * 100 + (10000 - llabs(util - 5000)) / 2;
}

Status optional_int(const map<string, string> &args, const string &key, i64 fallback, i64 &value) {
    if (!has_key(args, key)) {
        value = fallback;
        return Status::Ok;
    }
    return parse_int(args.at(key), 0, 1000000, value);
}
} // namespace

Status engine::apply_filter(const Registry &registry, const map<string, string> &args,
                            const MetricsCalculator &metrics, vector<string> &out) {
    Status status = reject_extra(args, {"capacity_min", "skill_min", "load_max"});
    if (status != Status::Ok) return status;
    i64 capacity_min = 0;
    i64 skill_min = 0;
    i64 load_max = 0;
    status = optional_int(args, "capacity_min", 0, capacity_min);
    if (status != Status::Ok) return status;
    status = optional_int(args, "skill_min", 0, skill_min);
    if (status != Status::Ok) return status;
    status = optional_int(args, "load_max", 1000000, load_max);
    if (status != Status::Ok) return status;
    vector<pair<const Employee *, i64>> matches;
    for (const Employee *employee : registry.sorted_employees()) {
        i64 load = registry.load(employee->emp_id);
        if (employee->capacity >= capacity_min && employee->skill >= skill_min && load <= load_max) {
            matches.emplace_back(employee, load);
        }
    }
    out.push_back("OK FILTER matched=" + to_string(matches.size()));
    for (const auto &match : matches) out.push_back(metrics.employee_line(*match.first, match.second));
    return Status::Ok;
}

Status engine::run_leaderboard(const Registry &registry, const map<string, string> &args,
                               const MetricsCalculator &metrics, vector<string> &out) {
    Status status = reject_extra(args, {"top", "metric"});
    if (status != Status::Ok) return status;
    if (!has_key(args, "top") || !has_key(args, "metric")) return Status::Syntax;
    i64 top = 0;
    status = parse_int(args.at("top"), 1, 100, top);
    if (status != Status::Ok) return status;
    string metric;
    for (char ch : args.at("metric")) metric.push_back(static_cast<char>(tolower(static_cast<unsigned char>(ch))));
    if (metric != "load" && metric != "util" && metric != "score") return Status::Arg;
    if (registry.employees.empty()) return Status::Empty;
    vector<Ranked> rows;
    vector<i64> loads;
    for (const Employee *employee : registry.sorted_employees()) {
        i64 load = registry.load(employee->emp_id);
        loads.push_back(load);
        rows.push_back(Ranked{employee, load, metric_value(*employee, load, metric)});
    }
    sort(rows.begin(), rows.end(), [](const Ranked &left, const Ranked &right) {
        if (left.value != right.value) return left.value > right.value;
        return left.employee->emp_id < right.employee->emp_id;
    });
    if (static_cast<i64>(rows.size()) > top) rows.resize(static_cast<size_t>(top));
    out.push_back(metrics.summary_line(registry, loads));
    out.push_back("METRIC name=" + metric + " top=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        const Employee &employee = *rows[index].employee;
        out.push_back("RANK " + to_string(index + 1) + " emp=" + employee.emp_id + " name=" + employee.name +
                      " load=" + to_string(rows[index].load) +
                      " util=" + to_string(utilization(rows[index].load, employee.capacity)) +
                      " score=" + to_string(rows[index].value));
    }
    return Status::Ok;
}
