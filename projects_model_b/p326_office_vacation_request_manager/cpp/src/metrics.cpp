#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

struct DeptStats {
    i64 people = 0;
    i64 used = 0;
    i64 capacity = 0;
};

vector<string> summary_report(const Registry &registry) {
    const map<string, i64> counts = registry.counts_by_status();
    i64 approved_days = 0;
    for (const auto &entry : registry.requests) {
        if (entry.second.status == APPROVED) approved_days += entry.second.days;
    }
    i64 used_total = 0;
    i64 capacity = 0;
    map<string, DeptStats> departments;
    for (const auto &entry : registry.employees) {
        const Employee &employee = entry.second;
        used_total += employee.used;
        capacity += employee_capacity(employee);
        DeptStats &dept = departments[employee.dept];
        dept.people += 1;
        dept.used += employee.used;
        dept.capacity += employee_capacity(employee);
    }
    vector<string> lines{
        "OK REPORT employees=" + to_string(registry.employees.size()) +
        " requests=" + to_string(registry.requests.size()) +
        " pending=" + to_string(counts.at(PENDING)) +
        " approved=" + to_string(counts.at(APPROVED)) +
        " rejected=" + to_string(counts.at(REJECTED)) +
        " cancelled=" + to_string(counts.at(CANCELLED)) +
        " approved_days=" + to_string(approved_days) +
        " used_total=" + to_string(used_total) +
        " utilization_bp=" + to_string(basis_points(used_total, capacity))};
    for (const auto &entry : departments) {
        const DeptStats &dept = entry.second;
        lines.push_back("DEPT dept=" + entry.first + " employees=" +
                        to_string(dept.people) + " used=" + to_string(dept.used) +
                        " capacity=" + to_string(dept.capacity) +
                        " utilization_bp=" + to_string(basis_points(dept.used, dept.capacity)));
    }
    return lines;
}

vector<string> leaderboard_report(const Registry &registry, int top) {
    vector<const Employee *> ranked;
    for (const auto &entry : registry.employees) ranked.push_back(&entry.second);
    sort(ranked.begin(), ranked.end(), [](const Employee *left, const Employee *right) {
        if (left->used != right->used) return left->used > right->used;
        return left->emp < right->emp;
    });
    const int shown = min(top, static_cast<int>(ranked.size()));
    vector<string> lines{"OK REPORT mode=leaderboard count=" + to_string(shown) +
                         " top=" + to_string(top)};
    for (int index = 0; index < shown; ++index) {
        const Employee &employee = *ranked[static_cast<size_t>(index)];
        lines.push_back("RANK rank=" + to_string(index + 1) + " emp=" + employee.emp +
                        " dept=" + employee.dept + " used=" + to_string(employee.used) +
                        " balance=" + to_string(employee.balance) +
                        " capacity=" + to_string(employee_capacity(employee)) +
                        " utilization_bp=" +
                        to_string(basis_points(employee.used, employee_capacity(employee))));
    }
    return lines;
}

}  // namespace

i64 engine::basis_points(i64 used, i64 capacity) {
    if (capacity <= 0) return 0;
    return used * 10000 / capacity;
}

vector<string> engine::render_report(const Registry &registry, const Args &args) {
    require_keys(args, {}, {"mode", "top"});
    const auto mode_it = args.find("mode");
    string mode = mode_it == args.end() ? "summary" : mode_it->second;
    transform(mode.begin(), mode.end(), mode.begin(),
              [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    if (mode == "summary") {
        if (args.find("top") != args.end()) throw CommandError(Status::BadArg);
        return summary_report(registry);
    }
    if (mode == "leaderboard") {
        const auto top_it = args.find("top");
        const i64 top = parse_i64(top_it == args.end() ? "3" : top_it->second, 1, 20);
        return leaderboard_report(registry, static_cast<int>(top));
    }
    throw CommandError(Status::BadArg);
}
