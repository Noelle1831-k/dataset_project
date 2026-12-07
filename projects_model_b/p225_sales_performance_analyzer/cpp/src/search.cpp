#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kFilterKeys = {"region", "status", "min", "max", "sort", "desc", "limit"};
const vector<string> kRegions = {"NORTH", "SOUTH", "EAST", "WEST"};
const vector<string> kStatuses = {"OPEN", "CLOSED", "REFUNDED"};
const vector<string> kSorts = {"AMOUNT", "UNITS", "ID", "REP"};

void reject_unknown(const Fields &fields, const vector<string> &allowed) {
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw Err("ERR BAD_ARG");
        }
    }
}

string primary_text(const Deal &deal, const string &sort_key) {
    if (sort_key == "rep") {
        return deal.rep;
    }
    return deal.id;
}

i64 primary_number(const Deal &deal, const string &sort_key) {
    return sort_key == "units" ? static_cast<i64>(deal.units) : deal.amount;
}

}  // namespace

Criteria engine::srch_parse(const Fields &fields) {
    reject_unknown(fields, kFilterKeys);
    Criteria criteria;
    if (fields.count("region") != 0) {
        criteria.region = lex_choice(fields.at("region"), kRegions, "region");
        criteria.has_region = true;
    }
    if (fields.count("status") != 0) {
        criteria.status = lex_choice(fields.at("status"), kStatuses, "status");
        criteria.has_status = true;
    }
    if (fields.count("min") != 0) {
        criteria.low = lex_int(fields.at("min"), 0, kMaxAmount, "min");
    }
    if (fields.count("max") != 0) {
        criteria.high = lex_int(fields.at("max"), 0, kMaxAmount, "max");
    }
    if (criteria.low > criteria.high) {
        throw Err("ERR BAD_ARG");
    }
    if (fields.count("sort") != 0) {
        string choice = lex_choice(fields.at("sort"), kSorts, "sort");
        criteria.sort_key.clear();
        for (char ch : choice) {
            criteria.sort_key.push_back(static_cast<char>(ch >= 'A' && ch <= 'Z' ? ch + 32 : ch));
        }
    }
    if (fields.count("desc") != 0) {
        criteria.descending = lex_int(fields.at("desc"), 0, 1, "desc") == 1;
    }
    if (fields.count("limit") != 0) {
        criteria.limit = static_cast<int>(lex_int(fields.at("limit"), 1, 50, "limit"));
    }
    return criteria;
}

vector<Deal> engine::srch_select(const Registry &registry, const Fields &fields) {
    Criteria criteria = srch_parse(fields);
    vector<Deal> picked;
    for (const Deal &deal : registry.all()) {
        if (criteria.has_region && deal.region != criteria.region) {
            continue;
        }
        if (criteria.has_status && deal.status != criteria.status) {
            continue;
        }
        if (deal.amount < criteria.low || deal.amount > criteria.high) {
            continue;
        }
        picked.push_back(deal);
    }
    bool numeric = criteria.sort_key == "amount" || criteria.sort_key == "units";
    sort(picked.begin(), picked.end(), [&criteria, numeric](const Deal &left, const Deal &right) {
        int compare = 0;
        if (numeric) {
            i64 x = primary_number(left, criteria.sort_key);
            i64 y = primary_number(right, criteria.sort_key);
            compare = x < y ? -1 : (x > y ? 1 : 0);
            if (compare != 0) {
                return criteria.descending ? compare > 0 : compare < 0;
            }
        } else {
            string x = primary_text(left, criteria.sort_key);
            string y = primary_text(right, criteria.sort_key);
            compare = x < y ? -1 : (x > y ? 1 : 0);
            if (compare != 0) {
                return criteria.descending ? compare > 0 : compare < 0;
            }
        }
        return left.id < right.id;
    });
    if (static_cast<int>(picked.size()) > criteria.limit) {
        picked.resize(static_cast<size_t>(criteria.limit));
    }
    return picked;
}

vector<Row> engine::srch_leaderboard(const Registry &registry, const Fields &fields) {
    reject_unknown(fields, vector<string>{"k"});
    if (fields.count("k") == 0) {
        throw Err("ERR BAD_ARG");
    }
    int k = static_cast<int>(lex_int(fields.at("k"), 1, 20, "k"));
    map<string, Row> buckets;
    for (const Deal &deal : registry.all()) {
        if (deal.status != "CLOSED") {
            continue;
        }
        Row &row = buckets[deal.rep];
        row.rep = deal.rep;
        row.revenue += deal.amount;
        row.deals += 1;
    }
    vector<Row> rows;
    for (const auto &entry : buckets) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Row &left, const Row &right) {
        if (left.revenue != right.revenue) {
            return left.revenue > right.revenue;
        }
        if (left.deals != right.deals) {
            return left.deals > right.deals;
        }
        return left.rep < right.rep;
    });
    if (static_cast<int>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}
