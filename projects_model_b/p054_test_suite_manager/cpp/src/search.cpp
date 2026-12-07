#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool known_key(const string &key) {
    return key == "suite" || key == "status" || key == "priority" ||
           key == "min_duration" || key == "max_duration";
}

bool duplicate_key(const Filters &criteria, const string &key) {
    if (key == "suite") {
        return criteria.has_suite;
    }
    if (key == "status") {
        return criteria.has_status;
    }
    if (key == "priority") {
        return criteria.has_priority;
    }
    if (key == "min_duration") {
        return criteria.has_min;
    }
    return criteria.has_max;
}

}  // namespace

Filters parse_filters(const vector<string> &tokens) {
    Filters criteria;
    for (const string &token : tokens) {
        size_t mark = token.find('=');
        if (mark == string::npos || mark == 0) {
            throw LexError{"SYNTAX"};
        }
        string key = token.substr(0, mark);
        string value = token.substr(mark + 1);
        if (!known_key(key)) {
            throw LexError{"ARG"};
        }
        if (duplicate_key(criteria, key)) {
            throw LexError{"ARG"};
        }
        if (value.empty()) {
            throw LexError{"ARG"};
        }
        if (key == "suite") {
            if (!is_name(value)) {
                throw LexError{"ARG"};
            }
            criteria.suite = value;
            criteria.has_suite = true;
        } else if (key == "status") {
            criteria.status = decode_status(value);
            criteria.has_status = true;
        } else if (key == "priority") {
            criteria.priority = static_cast<int>(decode_int(value, kPriorityMin, kPriorityMax));
            criteria.has_priority = true;
        } else if (key == "min_duration") {
            criteria.min_duration = decode_int(value, 0, kDurationMax);
            criteria.has_min = true;
        } else {
            criteria.max_duration = decode_int(value, 0, kDurationMax);
            criteria.has_max = true;
        }
    }
    return criteria;
}

bool matches(const TestCase &item, const Filters &criteria) {
    if (criteria.has_suite && item.suite != criteria.suite) {
        return false;
    }
    if (criteria.has_status && item.status != criteria.status) {
        return false;
    }
    if (criteria.has_priority && item.priority != criteria.priority) {
        return false;
    }
    if (criteria.has_min && item.duration_ms < criteria.min_duration) {
        return false;
    }
    if (criteria.has_max && item.duration_ms > criteria.max_duration) {
        return false;
    }
    return true;
}

vector<TestCase> filter_cases(const Registry &registry, const Filters &criteria) {
    vector<TestCase> hits;
    for (const TestCase &item : registry.all_cases()) {
        if (matches(item, criteria)) {
            hits.push_back(item);
        }
    }
    return hits;
}

vector<TestCase> run_plan(const vector<TestCase> &cases) {
    vector<TestCase> plan = cases;
    sort(plan.begin(), plan.end(), [](const TestCase &left, const TestCase &right) {
        if (left.priority != right.priority) {
            return left.priority < right.priority;
        }
        if (left.duration_ms != right.duration_ms) {
            return left.duration_ms < right.duration_ms;
        }
        return left.id < right.id;
    });
    return plan;
}

vector<SuiteRow> suite_ranking(const Registry &registry) {
    vector<SuiteRow> rows;
    for (const string &name : registry.suite_names()) {
        vector<TestCase> cases = registry.suite_cases(name);
        i64 total = 0;
        for (const TestCase &item : cases) {
            total += item.score();
        }
        SuiteRow row;
        row.name = name;
        row.count = static_cast<int>(cases.size());
        i64 divisor = cases.empty() ? 1 : static_cast<i64>(cases.size());
        row.score = total / divisor;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const SuiteRow &left, const SuiteRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.name < right.name;
    });
    return rows;
}

}  // namespace engine
