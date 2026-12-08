#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const char *status_code(Status status) {
  switch (status) {
    case Status::Ok:
      return "OK";
    case Status::BadArg:
      return "RANGE";
    case Status::NotFound:
      return "NOT_FOUND";
    case Status::Empty:
      return "EMPTY";
    case Status::NotInit:
      return "NOT_INIT";
    case Status::AlreadyInit:
      return "ALREADY_INIT";
    case Status::Bankrupt:
      return "BANKRUPT";
    case Status::UnknownKind:
      return "UNKNOWN_KIND";
    default:
      return "SYNTAX";
  }
}

Status Engine::init(i64 cash, i64 revenue, i64 opex) {
  if (ready_) {
    return Status::AlreadyInit;
  }
  if (cash < 0 || cash > kMoneyMax || opex < 0 || opex > kMoneyMax) {
    return Status::BadArg;
  }
  if (revenue < 0 || revenue > kRevMax) {
    return Status::BadArg;
  }
  company_ = dom_create(cash, revenue, opex);
  ready_ = true;
  return Status::Ok;
}

Status Engine::act(const string &kind_text, i64 amount) {
  if (!ready_) {
    return Status::NotInit;
  }
  if (company_.bankrupt) {
    return Status::Bankrupt;
  }
  ActionKind kind = ActionKind::Invest;
  if (!dom_kind_of(kind_text, kind)) {
    return Status::UnknownKind;
  }
  const string policy = dom_validate(company_, kind, amount);
  if (!policy.empty()) {
    return Status::BadArg;
  }
  journal_.record(company_);
  const i64 committed_turn = company_.turn;
  dom_apply(company_, kind, amount);
  company_.turn += 1;
  last_action_id_ = registry_.add(kind, amount, committed_turn).id;
  return Status::Ok;
}

Status Engine::step(i64 count) {
  if (!ready_) {
    return Status::NotInit;
  }
  if (company_.bankrupt) {
    return Status::Bankrupt;
  }
  if (count < 1 || count > kStepMax) {
    return Status::BadArg;
  }
  for (i64 tick = 0; tick < count; tick += 1) {
    company_.cash += dom_profit_rate(company_);
    company_.turn += 1;
    if (company_.cash < 0) {
      company_.bankrupt = true;
      break;
    }
  }
  return Status::Ok;
}

Status Engine::undo(i64 count) {
  if (!ready_) {
    return Status::NotInit;
  }
  if (count < 1 || count > kUndoMax) {
    return Status::BadArg;
  }
  if (journal_.depth() == 0) {
    return Status::Empty;
  }
  const size_t depth = static_cast<size_t>(count);
  if (!journal_.can_undo(depth) || registry_.active_count() < depth) {
    return Status::NotFound;
  }
  const int voided = registry_.void_last(depth);
  Company restored;
  if (voided < 0 || !journal_.rollback(depth, restored)) {
    return Status::NotFound;
  }
  company_ = restored;
  last_reverted_ = static_cast<i64>(voided);
  return Status::Ok;
}

Status Engine::report() {
  if (!ready_) {
    return Status::NotInit;
  }
  alerts_.clear();
  if (company_.price_bp > 12000) {
    alerts_.push_back("PRICE_HIGH");
  }
  if (company_.market_bp < 8000) {
    alerts_.push_back("MARKET_WEAK");
  }
  if (company_.opex > company_.revenue) {
    alerts_.push_back("COST_HEAVY");
  }
  return Status::Ok;
}

}  // namespace engine
