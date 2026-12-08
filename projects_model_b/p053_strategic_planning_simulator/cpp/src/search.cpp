#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace search {

vector<Plan*> filter_plans(const vector<Plan*>& plans, const string& sector, i64 minimum) {
    vector<Plan*> selected;
    for (Plan* plan : plans) {
        if (!sector.empty() && plan->sector != sector) {
            continue;
        }
        if (domain::score_plan(*plan) < minimum) {
            continue;
        }
        selected.push_back(plan);
    }
    return selected;
}

vector<Plan*> sort_plans(const vector<Plan*>& plans, const string& mode) {
    vector<Plan*> ordered = plans;
    if (mode == "id") {
        sort(ordered.begin(), ordered.end(), [](Plan* left, Plan* right) {
            return left->pid < right->pid;
        });
    } else if (mode == "progress") {
        sort(ordered.begin(), ordered.end(), [](Plan* left, Plan* right) {
            if (left->progress != right->progress) {
                return left->progress > right->progress;
            }
            return left->pid < right->pid;
        });
    } else {
        sort(ordered.begin(), ordered.end(), [](Plan* left, Plan* right) {
            i64 left_score = domain::score_plan(*left);
            i64 right_score = domain::score_plan(*right);
            if (left_score != right_score) {
                return left_score > right_score;
            }
            return left->pid < right->pid;
        });
    }
    return ordered;
}

vector<Plan*> top_k(const vector<Plan*>& plans, i64 limit) {
    if (limit <= 0) {
        return {};
    }
    if (static_cast<size_t>(limit) >= plans.size()) {
        return plans;
    }
    return vector<Plan*>(plans.begin(), plans.begin() + static_cast<size_t>(limit));
}

RankResult rank_plans(const vector<Plan*>& plans, const string& sector, i64 minimum,
                      const string& mode, i64 limit) {
    RankResult result;
    result.matched = filter_plans(plans, sector, minimum);
    vector<Plan*> ordered = sort_plans(result.matched, mode);
    result.shown = top_k(ordered, limit);
    return result;
}

}
}
