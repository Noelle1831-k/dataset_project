#include "app.hpp"

Ranked::Ranked(const Condition *item, int score) : condition(item), match(score) {}

int overlap_count(const std::vector<std::string> &left,
                  const std::vector<std::string> &right) {
    int total = 0;
    for (std::size_t index = 0; index < left.size(); index += 1) {
        if (std::find(right.begin(), right.end(), left[index]) != right.end()) {
            total += 1;
        }
    }
    return total;
}

void score_sets(const std::vector<std::string> &case_symptoms,
                const std::vector<std::string> &condition_symptoms,
                int &overlap, int &basis_points) {
    overlap = overlap_count(case_symptoms, condition_symptoms);
    int union_size = static_cast<int>(case_symptoms.size() + condition_symptoms.size()) - overlap;
    if (overlap == 0 || union_size == 0) {
        basis_points = 0;
        return;
    }
    basis_points = (10000 * overlap) / union_size;
}

std::vector<Ranked> rank_conditions(const Store &store,
                                    const std::vector<std::string> &symptoms) {
    std::vector<Ranked> candidates;
    for (std::map<std::string, Condition>::const_iterator it = store.conditions.begin();
         it != store.conditions.end(); ++it) {
        int overlap = 0;
        int score = 0;
        score_sets(symptoms, it->second.symptoms, overlap, score);
        if (overlap == 0) {
            continue;
        }
        candidates.push_back(Ranked(&it->second, score));
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const Ranked &left, const Ranked &right) {
                  if (left.match != right.match) {
                      return left.match > right.match;
                  }
                  if (left.condition->severity != right.condition->severity) {
                      return left.condition->severity > right.condition->severity;
                  }
                  if (left.condition->cost != right.condition->cost) {
                      return left.condition->cost < right.condition->cost;
                  }
                  return left.condition->cond_id < right.condition->cond_id;
              });
    if (candidates.size() > 5) {
        candidates.erase(candidates.begin() + 5, candidates.end());
    }
    return candidates;
}
