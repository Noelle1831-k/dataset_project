#include "common.hpp"

using namespace std;
using namespace engine;

static string team_statistics(const Registry &registry) {
    vector<Employee> employees = registry.all();
    if (employees.empty()) {
        return "ERR EMPTY";
    }
    vector<i64> values;
    for (const Employee &employee : employees) {
        values.push_back(dom_efficiency(employee));
    }
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    size_t high_load = 0;
    size_t low_morale = 0;
    for (const Employee &employee : employees) {
        if (employee.load >= 80) {
            ++high_load;
        }
        if (employee.morale < 50) {
            ++low_morale;
        }
    }
    size_t count = values.size();
    return "STATS count=" + to_string(count) + " avg_eff=" + to_string(total /
        static_cast<i64>(count)) + " median_eff=" + to_string(values[count / 2]) +
        " max_eff=" + to_string(values[count - 1]) + " min_eff=" + to_string(values[0]) +
        " high_load=" + to_string(high_load) + " low_morale=" + to_string(low_morale);
}

static string employee_detail(const Registry &registry,
                              const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    map<string, string> values;
    if (!lex_parse_kv(args, {"id"}, values) || values.count("id") == 0) {
        return "ERR SYNTAX";
    }
    const string &ident = values["id"];
    if (!lex_valid_id(ident)) {
        return "ERR ARG";
    }
    const Employee *employee = registry.find(ident);
    if (employee == nullptr) {
        return "ERR NOT_FOUND";
    }
    i64 eff = dom_efficiency(*employee);
    return "DETAIL id=" + employee->ident + " role=" + employee->role +
        " skill=" + to_string(employee->skill) + " morale=" + to_string(employee->morale) +
        " load=" + to_string(employee->load) + " eff=" + to_string(eff) +
        " band=" + dom_band_for(eff);
}

string engine::met_report(const Registry &registry,
                          const vector<string> &args) {
    return args.empty() ? team_statistics(registry) : employee_detail(registry, args);
}
