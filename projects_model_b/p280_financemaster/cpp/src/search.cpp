#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static bool srch_match(const Action &action, const QueryOptions &options) {
  if (options.status == "ok" && action.voided) {
    return false;
  }
  if (options.status == "void" && !action.voided) {
    return false;
  }
  if (options.has_kind && action.kind != options.kind) {
    return false;
  }
  if (options.has_low && action.amount < options.low) {
    return false;
  }
  if (options.has_high && action.amount > options.high) {
    return false;
  }
  return true;
}

vector<const Action *> srch_run(const Registry &registry,
                                const QueryOptions &options,
                                size_t &count_out) {
  vector<const Action *> rows;
  for (const Action &action : registry.items()) {
    if (srch_match(action, options)) {
      rows.push_back(&action);
    }
  }
  if (options.mode == "top") {
    sort(rows.begin(), rows.end(), [](const Action *left, const Action *right) {
      if (left->amount != right->amount) {
        return left->amount > right->amount;
      }
      return left->id < right->id;
    });
  } else if (options.mode == "amount") {
    sort(rows.begin(), rows.end(), [](const Action *left, const Action *right) {
      if (left->amount != right->amount) {
        return left->amount < right->amount;
      }
      return left->id < right->id;
    });
  } else {
    sort(rows.begin(), rows.end(), [](const Action *left, const Action *right) {
      return left->id < right->id;
    });
  }
  if (options.limit > 0 && static_cast<size_t>(options.limit) < rows.size()) {
    rows.resize(static_cast<size_t>(options.limit));
  }
  count_out = rows.size();
  return rows;
}

}  // namespace engine
