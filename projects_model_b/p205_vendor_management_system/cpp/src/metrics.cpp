#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::domain;

namespace {

struct GroupAcc {
    i64 n;
    i64 spend;
    i64 perfTotal;
    GroupAcc() : n(0), spend(0), perfTotal(0) {}
};

struct GroupRow {
    string key;
    i64 n;
    i64 spend;
    i64 perfMean;
};

string groupKey(const Vendor &vendor, const string &group) {
    if (group == "status") {
        return vendor.status;
    }
    if (group == "tier") {
        return "T" + to_string(vendor.tier);
    }
    return vendor.category;
}

bool isGroupKey(const string &group) {
    return group == "status" || group == "tier" || group == "category" || group == "none";
}

}  // namespace

i64 engine::meanOf(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::medianOf(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> data = values;
    sort(data.begin(), data.end());
    size_t mid = data.size() / 2;
    if (data.size() % 2 == 1) {
        return data[mid];
    }
    return (data[mid - 1] + data[mid]) / 2;
}

i64 engine::percentileOf(const vector<i64> &values, int pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> data = values;
    sort(data.begin(), data.end());
    size_t index = ((data.size() - 1) * static_cast<size_t>(pct)) / 100;
    return data[index];
}

vector<string> engine::handleReport(Repository &reg, JournalLog &jrn, const Token &tok) {
    if (!tok.pos.empty()) {
        return fail("SYNTAX", "report takes options only");
    }
    for (const auto &entry : tok.kv) {
        if (entry.first != "group" && entry.first != "top") {
            return fail("ARG", "unknown option " + entry.first);
        }
    }
    string group = "none";
    if (tok.kv.find("group") != tok.kv.end()) {
        group = tok.kv.at("group");
    }
    if (!isGroupKey(group)) {
        return fail("ARG", "unknown group " + group);
    }
    i64 top = 0;
    if (tok.kv.find("top") != tok.kv.end()) {
        if (!decodeInt(tok.kv.at("top"), 1, 100, top)) {
            return fail("RANGE", "top out of range");
        }
    }
    if (reg.count() == 0) {
        return fail("EMPTY", "no vendors registered");
    }
    vector<Vendor> vendors = reg.ordered();
    vector<i64> perfValues;
    vector<i64> riskValues;
    for (size_t index = 0; index < vendors.size(); ++index) {
        perfValues.push_back(vendors[index].perf());
        riskValues.push_back(vendors[index].risk());
    }
    vector<string> lines;
    lines.push_back("OK REPORT vendors=" + to_string(reg.count()) + " spend_total="
                    + to_string(reg.spendTotal()) + " perf_mean=" + to_string(meanOf(perfValues))
                    + " perf_median=" + to_string(medianOf(perfValues)) + " perf_p90="
                    + to_string(percentileOf(perfValues, 90)) + " risk_mean="
                    + to_string(meanOf(riskValues)) + " active="
                    + to_string(reg.statusCount(STATUS_ACTIVE)) + " probation="
                    + to_string(reg.statusCount(STATUS_PROBATION)) + " suspended="
                    + to_string(reg.statusCount(STATUS_SUSPENDED)));
    lines.push_back("JOURNAL pushed=" + to_string(jrn.pushedCount()) + " depth="
                    + to_string(jrn.depth()) + " rollbacks=" + to_string(jrn.rollbackCount())
                    + " last=" + jrn.lastTag());
    if (group != "none") {
        map<string, GroupAcc> buckets;
        for (size_t index = 0; index < vendors.size(); ++index) {
            const string key = groupKey(vendors[index], group);
            GroupAcc &acc = buckets[key];
            acc.n += 1;
            acc.spend += vendors[index].spend;
            acc.perfTotal += vendors[index].perf();
        }
        vector<GroupRow> rows;
        for (const auto &entry : buckets) {
            GroupRow row;
            row.key = entry.first;
            row.n = entry.second.n;
            row.spend = entry.second.spend;
            row.perfMean = entry.second.n == 0 ? 0 : entry.second.perfTotal / entry.second.n;
            rows.push_back(row);
        }
        sort(rows.begin(), rows.end(), [](const GroupRow &left, const GroupRow &right) {
            if (left.n != right.n) {
                return left.n > right.n;
            }
            return left.key < right.key;
        });
        if (top > 0 && static_cast<i64>(rows.size()) > top) {
            rows.resize(static_cast<size_t>(top));
        }
        for (size_t index = 0; index < rows.size(); ++index) {
            lines.push_back("G key=" + rows[index].key + " n=" + to_string(rows[index].n)
                            + " spend=" + to_string(rows[index].spend) + " perf_mean="
                            + to_string(rows[index].perfMean));
        }
    }
    return lines;
}
