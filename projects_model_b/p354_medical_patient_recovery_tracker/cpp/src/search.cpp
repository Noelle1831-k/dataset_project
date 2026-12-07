#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool has_kind(const Patient &patient, const std::string &kind) {
    for (size_t index = 0; index < patient.milestones.size(); ++index) {
        if (patient.milestones[index].kind == kind) {
            return true;
        }
    }
    return false;
}

int compare_text(const std::string &left, const std::string &right) {
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

bool by_id(const Patient *left, const Patient *right) {
    return compare_text(left->pid, right->pid) < 0;
}

bool by_name(const Patient *left, const Patient *right) {
    int order = compare_text(left->name, right->name);
    if (order != 0) {
        return order < 0;
    }
    return compare_text(left->pid, right->pid) < 0;
}

bool by_score(const Patient *left, const Patient *right) {
    i64 left_score = left->score();
    i64 right_score = right->score();
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return compare_text(left->pid, right->pid) < 0;
}

}  // namespace

bool engine::srch_sort_valid(const std::string &sort_key) {
    return sort_key == "score" || sort_key == "id" || sort_key == "name";
}

bool engine::srch_matches(const Patient &patient, const std::string *status,
                          const std::string *plan, const std::string *kind,
                          bool has_min, i64 min_score) {
    if (status != nullptr && patient.status != *status) {
        return false;
    }
    if (plan != nullptr && patient.plan != *plan) {
        return false;
    }
    if (has_min && patient.score() < min_score) {
        return false;
    }
    if (kind != nullptr && !has_kind(patient, *kind)) {
        return false;
    }
    return true;
}

std::vector<Patient *> engine::srch_filter(Registry &registry, const std::string *status,
                                           const std::string *plan, const std::string *kind,
                                           bool has_min, i64 min_score,
                                           const std::string &sort_key, i64 limit) {
    vector<Patient *> selected;
    vector<Patient *> rows = registry.scan();
    for (size_t index = 0; index < rows.size(); ++index) {
        if (srch_matches(*rows[index], status, plan, kind, has_min, min_score)) {
            selected.push_back(rows[index]);
        }
    }
    if (sort_key == "id") {
        sort(selected.begin(), selected.end(), by_id);
    } else if (sort_key == "name") {
        sort(selected.begin(), selected.end(), by_name);
    } else {
        sort(selected.begin(), selected.end(), by_score);
    }
    if (limit > 0 && limit < static_cast<i64>(selected.size())) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

std::vector<std::pair<i64, Patient *>> engine::srch_leaderboard(Registry &registry, i64 top_k) {
    vector<Patient *> rows = registry.scan();
    sort(rows.begin(), rows.end(), by_score);
    vector<pair<i64, Patient *>> ranked;
    for (size_t index = 0; index < rows.size(); ++index) {
        if (static_cast<i64>(index) >= top_k) {
            break;
        }
        ranked.push_back(make_pair(static_cast<i64>(index) + 1, rows[index]));
    }
    return ranked;
}
