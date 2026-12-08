#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::record(const Company &company) {
  snapshots_.push_back(company);
}

bool Journal::rollback(size_t n, Company &out) {
  if (!can_undo(n)) {
    return false;
  }
  const size_t base = snapshots_.size() - n;
  out = snapshots_[base];
  snapshots_.erase(snapshots_.begin() + static_cast<long>(base), snapshots_.end());
  return true;
}

Company jrn_replay(const Company &seed, const vector<Action> &actions) {
  Company state = seed;
  for (const Action &action : actions) {
    if (!action.voided) {
      dom_apply(state, action.kind, action.amount);
    }
  }
  return state;
}

string jrn_audit_summary(const Journal &journal) {
  if (journal.depth() == 0) {
    return "JOURNAL empty";
  }
  char buffer[96];
  snprintf(buffer, sizeof(buffer), "JOURNAL depth=%lld",
           static_cast<long long>(journal.depth()));
  return string(buffer);
}

}  // namespace engine
