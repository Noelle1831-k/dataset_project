#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool matches(const Entity& entity, const Criteria& crit) {
  if (crit.has_channel && entity.channel != crit.channel) {
    return false;
  }
  if (crit.has_status && entity.status != crit.status) {
    return false;
  }
  const i64 score = entity.score();
  return score >= crit.min_score && score <= crit.max_score;
}

bool by_id(const Entity* left, const Entity* right) {
  return left->ident < right->ident;
}

}  // namespace

vector<Entity*> srch_select(vector<Entity*> rows, const Criteria& crit, const string& mode,
                            i64 limit) {
  vector<Entity*> picked;
  for (Entity* entity : rows) {
    if (matches(*entity, crit)) {
      picked.push_back(entity);
    }
  }
  if (mode == "id") {
    sort(picked.begin(), picked.end(), by_id);
  } else if (mode == "bytes") {
    sort(picked.begin(), picked.end(), [](const Entity* left, const Entity* right) {
      if (left->nbytes != right->nbytes) {
        return left->nbytes > right->nbytes;
      }
      return left->ident < right->ident;
    });
  } else {
    sort(picked.begin(), picked.end(), [](const Entity* left, const Entity* right) {
      const i64 ls = left->score();
      const i64 rs = right->score();
      if (ls != rs) {
        return ls > rs;
      }
      return left->ident < right->ident;
    });
  }
  if (limit > 0 && static_cast<i64>(picked.size()) > limit) {
    picked.resize(static_cast<size_t>(limit));
  }
  return picked;
}

}  // namespace engine
