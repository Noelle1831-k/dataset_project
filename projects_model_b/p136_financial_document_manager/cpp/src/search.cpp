#include "common.hpp"

namespace engine {
using namespace std;

bool srch_sort_key(const string &mode) {
    return mode == "amount_desc" || mode == "amount_asc" ||
           mode == "security_desc" || mode == "id_asc";
}

static bool comes_before(const Document &left, const Document &right,
                         const string &mode) {
    if (mode == "amount_desc" && left.amount != right.amount) {
        return left.amount > right.amount;
    }
    if (mode == "amount_asc" && left.amount != right.amount) {
        return left.amount < right.amount;
    }
    if (mode == "security_desc" && left.security != right.security) {
        return left.security > right.security;
    }
    return left.doc_id < right.doc_id;
}

vector<Document> srch_filter(const vector<Document> &records,
                             const string &category, i64 minimum, i64 maximum,
                             i64 security, const string &mode, i64 limit) {
    vector<Document> selected;
    for (const Document &doc : records) {
        if (category != "*" && doc.category != category) {
            continue;
        }
        if (doc.amount < minimum || doc.amount > maximum ||
            doc.security < security) {
            continue;
        }
        selected.push_back(doc);
    }
    sort(selected.begin(), selected.end(),
         [&mode](const Document &left, const Document &right) {
             return comes_before(left, right, mode);
         });
    if (limit > 0 && static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

vector<CategoryTotal> srch_totals(const vector<Document> &records, i64 day) {
    map<string, CategoryTotal> groups;
    for (const Document &doc : records) {
        if (dom_state(doc, day) == DocState::Expired) {
            continue;
        }
        CategoryTotal &entry = groups[doc.category];
        entry.name = doc.category;
        entry.count += 1;
        entry.amount += doc.amount;
    }
    vector<CategoryTotal> ranking;
    for (const auto &entry : groups) {
        ranking.push_back(entry.second);
    }
    sort(ranking.begin(), ranking.end(),
         [](const CategoryTotal &left, const CategoryTotal &right) {
             if (left.amount != right.amount) {
                 return left.amount > right.amount;
             }
             return left.name < right.name;
         });
    return ranking;
}

vector<CategoryTotal> srch_top(const vector<Document> &records, i64 day, i64 top_k) {
    vector<CategoryTotal> ranking = srch_totals(records, day);
    if (static_cast<i64>(ranking.size()) > top_k) {
        ranking.resize(static_cast<size_t>(top_k));
    }
    return ranking;
}
}
