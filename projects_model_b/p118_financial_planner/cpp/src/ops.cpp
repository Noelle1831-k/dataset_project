#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
  return registry_;
}

vector<string> OperationEngine::apply(const string &command, const vector<string> &tokens) {
  if (command == "ACCOUNT") {
    return do_account(tokens);
  }
  if (command == "BUDGET") {
    return do_budget(tokens);
  }
  if (command == "ENTRY") {
    return do_entry(tokens);
  }
  if (command == "GOAL") {
    return do_goal(tokens);
  }
  if (command == "FUND") {
    return do_fund(tokens);
  }
  if (command == "REMOVE") {
    return do_remove(tokens);
  }
  if (command == "ROLLBACK") {
    return do_rollback(tokens);
  }
  throw Failure{"BAD_SYNTAX"};
}

vector<string> OperationEngine::do_account(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"id", "name", "type", "open"});
  require_keys(pairs, {"id", "name", "type"});
  string account_id = decode_name(pairs.at("id"));
  string name = decode_name(pairs.at("name"));
  string kind = decode_choice(pairs.at("type"), {"checking", "savings", "credit", "investment"});
  i64 opened = 0;
  auto optional = pairs.find("open");
  if (optional != pairs.end()) {
    opened = decode_int(optional->second, 0, kMaxDay);
  }
  if (registry_.accounts.find(account_id) != registry_.accounts.end()) {
    throw Failure{"DUPLICATE"};
  }
  journal_.record("accounts", account_id, absent());
  registry_.add_account(make_account(account_id, name, kind, opened));
  return {"OK ACCOUNT id=" + account_id + " name=" + name + " type=" + kind};
}

vector<string> OperationEngine::do_budget(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"cat", "limit"});
  require_keys(pairs, {"cat", "limit"});
  string category = decode_name(pairs.at("cat"));
  i64 limit = decode_int(pairs.at("limit"), 1, kMaxCents);
  Snapshot before = absent();
  const Budget *previous = registry_.find_budget(category);
  if (previous != nullptr) {
    before = snap(*previous);
  }
  journal_.record("budgets", category, before);
  registry_.put_budget(make_budget(category, limit));
  return {"OK BUDGET cat=" + category + " limit=" + to_string(limit)};
}

vector<string> OperationEngine::do_entry(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"id", "acct", "kind", "cat", "amt", "day"});
  require_keys(pairs, {"id", "acct", "kind", "cat", "amt", "day"});
  string entry_id = decode_name(pairs.at("id"));
  string account_id = decode_name(pairs.at("acct"));
  string kind = decode_choice(pairs.at("kind"), {"expense", "income"});
  string category = decode_name(pairs.at("cat"));
  i64 amount = decode_int(pairs.at("amt"), 1, kMaxCents);
  i64 day = decode_int(pairs.at("day"), 0, kMaxDay);
  if (registry_.entries.find(entry_id) != registry_.entries.end()) {
    throw Failure{"DUPLICATE"};
  }
  registry_.account(account_id);
  journal_.record("entries", entry_id, absent());
  registry_.add_entry(make_entry(entry_id, account_id, kind, category, amount, day));
  vector<string> lines;
  lines.push_back("OK ENTRY id=" + entry_id + " kind=" + kind + " amt=" +
                  to_string(amount) + " cat=" + category + " day=" + to_string(day));
  if (kind == "expense") {
    vector<string> alerts = check_budget(category);
    lines.insert(lines.end(), alerts.begin(), alerts.end());
  }
  return lines;
}

vector<string> OperationEngine::do_goal(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"id", "name", "target", "by"});
  require_keys(pairs, {"id", "name", "target", "by"});
  string goal_id = decode_name(pairs.at("id"));
  string name = decode_name(pairs.at("name"));
  i64 target = decode_int(pairs.at("target"), 1, kMaxCents);
  i64 deadline = decode_int(pairs.at("by"), 0, kMaxDay);
  if (registry_.goals.find(goal_id) != registry_.goals.end()) {
    throw Failure{"DUPLICATE"};
  }
  journal_.record("goals", goal_id, absent());
  registry_.add_goal(make_goal(goal_id, name, target, deadline));
  return {"OK GOAL id=" + goal_id + " target=" + to_string(target) + " by=" +
          to_string(deadline)};
}

vector<string> OperationEngine::do_fund(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"goal", "amt"});
  require_keys(pairs, {"goal", "amt"});
  string goal_id = decode_name(pairs.at("goal"));
  i64 amount = decode_int(pairs.at("amt"), 1, kMaxCents);
  Goal &goal = registry_.goal(goal_id);
  bool was_met = goal_status(goal) == "MET";
  journal_.record("goals", goal_id, snap(goal));
  goal.funded += amount;
  i64 progress = util_bp(goal.funded, goal.target);
  vector<string> lines;
  lines.push_back("OK FUND goal=" + goal_id + " amt=" + to_string(amount) +
                  " funded=" + to_string(goal.funded) + " progress_bp=" +
                  to_string(progress));
  if (!was_met && goal_status(goal) == "MET") {
    lines.push_back("ALERT GOAL_MET id=" + goal_id + " funded=" +
                    to_string(goal.funded) + " target=" + to_string(goal.target));
  }
  return lines;
}

vector<string> OperationEngine::do_remove(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"id", "kind"});
  require_keys(pairs, {"id", "kind"});
  string entity_id = decode_name(pairs.at("id"));
  string kind = decode_choice(pairs.at("kind"), {"account", "entry", "goal"});
  string collection = kind == "account" ? "accounts" : (kind == "entry" ? "entries" : "goals");
  Snapshot before = absent();
  if (kind == "account") {
    const Account *found = registry_.find_account(entity_id);
    if (found == nullptr) {
      throw Failure{"NOT_FOUND"};
    }
    before = snap(*found);
  } else if (kind == "entry") {
    const Entry *found = registry_.find_entry(entity_id);
    if (found == nullptr) {
      throw Failure{"NOT_FOUND"};
    }
    before = snap(*found);
  } else {
    const Goal *found = registry_.find_goal(entity_id);
    if (found == nullptr) {
      throw Failure{"NOT_FOUND"};
    }
    before = snap(*found);
  }
  journal_.record(collection, entity_id, before);
  registry_.drop(collection, entity_id);
  return {"OK REMOVE kind=" + kind + " id=" + entity_id};
}

vector<string> OperationEngine::do_rollback(const vector<string> &tokens) {
  auto pairs = parse_pairs(tokens, {"n"});
  require_keys(pairs, {"n"});
  i64 requested = decode_int(pairs.at("n"), 1, 1000000000LL);
  if (journal_.depth() == 0) {
    throw Failure{"EMPTY"};
  }
  i64 undone = journal_.rollback(requested, registry_);
  return {"ROLLBACK undone=" + to_string(undone) + " requested=" +
          to_string(requested) + " journal=" + to_string(journal_.depth())};
}

vector<string> OperationEngine::check_budget(const string &cat) {
  const Budget *budget = registry_.find_budget(cat);
  if (budget == nullptr) {
    return {};
  }
  i64 spend = registry_.category_spend(cat);
  if (spend <= budget->limit) {
    return {};
  }
  return {"ALERT BUDGET_EXCEEDED cat=" + cat + " spend=" + to_string(spend) +
          " limit=" + to_string(budget->limit) + " util_bp=" +
          to_string(util_bp(spend, budget->limit))};
}
