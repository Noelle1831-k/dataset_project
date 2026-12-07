#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const TestCase &item) {
    if (cases.find(item.id) != cases.end()) {
        return false;
    }
    cases[item.id] = item;
    suites[item.suite].insert(item.id);
    return true;
}

Status Registry::find(const string &id, TestCase &out) const {
    auto it = cases.find(id);
    if (it == cases.end()) {
        return Status::NotFound;
    }
    out = it->second;
    return Status::Ok;
}

bool Registry::remove(const string &id, TestCase &out) {
    auto it = cases.find(id);
    if (it == cases.end()) {
        return false;
    }
    out = it->second;
    cases.erase(it);
    auto bucket = suites.find(out.suite);
    if (bucket != suites.end()) {
        bucket->second.erase(id);
        if (bucket->second.empty()) {
            suites.erase(bucket);
        }
    }
    return true;
}

size_t Registry::total() const {
    return cases.size();
}

vector<string> Registry::suite_names() const {
    vector<string> names;
    for (const auto &entry : suites) {
        names.push_back(entry.first);
    }
    return names;
}

vector<TestCase> Registry::suite_cases(const string &suite) const {
    vector<TestCase> result;
    auto bucket = suites.find(suite);
    if (bucket == suites.end()) {
        return result;
    }
    for (const string &id : bucket->second) {
        result.push_back(cases.at(id));
    }
    return result;
}

vector<TestCase> Registry::all_cases() const {
    vector<string> ids;
    for (const auto &entry : cases) {
        ids.push_back(entry.first);
    }
    sort(ids.begin(), ids.end());
    vector<TestCase> result;
    for (const string &id : ids) {
        result.push_back(cases.at(id));
    }
    return result;
}

map<string, TestCase> Registry::snapshot() const {
    return map<string, TestCase>(cases.begin(), cases.end());
}

void Registry::restore(const map<string, TestCase> &records) {
    cases.clear();
    suites.clear();
    for (const auto &entry : records) {
        add(restore_case(entry.second));
    }
}

map<string, int> Registry::status_counts() const {
    map<string, int> counts;
    for (const string &status : status_words()) {
        counts[status] = 0;
    }
    for (const auto &entry : cases) {
        counts[entry.second.status] += 1;
    }
    return counts;
}

}  // namespace engine
