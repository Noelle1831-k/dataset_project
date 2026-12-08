#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
Result fail(const string &error) { return Result{{}, error, false}; }
Result ok(const string &line) { return Result{{line}, "", false}; }
}

Result Operations::init(const map<string, string> &args) {
  string err = onlyKeys(args, {"budget", "target"});
  if (err.empty()) err = requireKeys(args, {"budget", "target"});
  if (!err.empty()) return fail(err);
  i64 budget = 0, target = 0;
  if (!parseInt(args.at("budget"), 0, kLimitMax, budget, err)) return fail(err);
  if (!parseInt(args.at("target"), 0, kLimitMax, target, err)) return fail(err);
  state = State(); state.budget = budget; state.target = target;
  registry.clear(); ready = true;
  return ok("OK INIT budget=" + to_string(budget) + " target=" + to_string(target) + " reputation=0 facilities=0 version=0");
}

Result Operations::build(const map<string, string> &args) {
  string err = onlyKeys(args, {"id", "kind", "cost", "appeal", "capacity"});
  if (err.empty()) err = requireKeys(args, {"id", "kind", "cost", "appeal", "capacity"});
  if (!err.empty()) return fail(err);
  string fid, kind;
  i64 cost = 0, appeal = 0, capacity = 0;
  if (!parseId(args.at("id"), fid, err)) return fail(err);
  if (!parseKind(args.at("kind"), kind, err)) return fail(err);
  if (!parseInt(args.at("cost"), 0, kLimitMax, cost, err)) return fail(err);
  if (!parseInt(args.at("appeal"), 0, 1000, appeal, err)) return fail(err);
  if (!parseInt(args.at("capacity"), 0, 10000, capacity, err)) return fail(err);
  if (registry.get(fid) != nullptr) return fail("DUP");
  if (cost > state.budget) return fail("BUDGET");
  registry.add(makeFacility(fid, kind, cost, appeal, capacity));
  state.budget -= cost;
  return ok("OK BUILD id=" + fid + " budget=" + to_string(state.budget) + " facilities=" + to_string(registry.count()));
}

Result Operations::update(const map<string, string> &args) {
  string err = onlyKeys(args, {"id", "appeal", "capacity"});
  if (err.empty()) err = requireKeys(args, {"id", "appeal", "capacity"});
  if (!err.empty()) return fail(err);
  string fid;
  i64 appeal = 0, capacity = 0;
  if (!parseId(args.at("id"), fid, err)) return fail(err);
  if (!parseInt(args.at("appeal"), 0, 1000, appeal, err)) return fail(err);
  if (!parseInt(args.at("capacity"), 0, 10000, capacity, err)) return fail(err);
  if (registry.update(fid, appeal, capacity) == nullptr) return fail("NOTFOUND");
  return ok("OK UPDATE id=" + fid + " appeal=" + to_string(appeal) + " capacity=" + to_string(capacity));
}

Result Operations::remove(const map<string, string> &args) {
  string err = onlyKeys(args, {"id"});
  if (err.empty()) err = requireKeys(args, {"id"});
  if (!err.empty()) return fail(err);
  string fid;
  if (!parseId(args.at("id"), fid, err)) return fail(err);
  if (!registry.remove(fid)) return fail("NOTFOUND");
  return ok("OK REMOVE id=" + fid + " facilities=" + to_string(registry.count()));
}

Result Operations::tick(const map<string, string> &args) {
  string err = onlyKeys(args, {"guests", "spend"});
  if (err.empty()) err = requireKeys(args, {"guests", "spend"});
  if (!err.empty()) return fail(err);
  i64 guests = 0, spend = 0;
  if (!parseInt(args.at("guests"), 0, kLimitMax, guests, err)) return fail(err);
  if (!parseInt(args.at("spend"), 0, kLimitMax, spend, err)) return fail(err);
  const vector<Facility> &items = registry.all();
  if (items.empty()) return fail("EMPTY");
  i64 capacity = 0, appeal = 0, upkeep = 0;
  for (const Facility &item : items) {
    capacity += item.capacity; appeal += item.appeal; upkeep += item.cost / 100 + 1;
  }
  i64 served = min(guests, capacity);
  i64 occupancy = capacity > 0 ? served * 10000 / capacity : 0;
  i64 quality = (appeal / static_cast<i64>(items.size())) * 10;
  i64 satisfaction = (occupancy + quality) / 2;
  i64 revenue = served * spend;
  i64 profit = revenue - upkeep;
  state.budget += profit;
  state.reputation += satisfaction / 10;
  state.ticks += 1; state.guests += served; state.revenue += revenue;
  return ok("OK TICK served=" + to_string(served) + " revenue=" + to_string(revenue) + " profit=" + to_string(profit) + " budget=" + to_string(state.budget) + " reputation=" + to_string(state.reputation) + " status=" + statusOf(state));
}

Result Operations::rollback(Journal &journal, const map<string, string> &args) {
  string err = onlyKeys(args, {"n"});
  if (err.empty()) err = requireKeys(args, {"n"});
  if (!err.empty()) return fail(err);
  i64 steps = 0;
  if (!parseInt(args.at("n"), 0, kLimitMax, steps, err)) return fail(err);
  Snapshot snapshot;
  if (!journal.rollback(steps, snapshot)) return fail("ROLLBACK");
  pair<State, vector<Facility>> restored = restore(snapshot);
  state = restored.first; registry.restore(restored.second);
  return ok("OK ROLLBACK n=" + to_string(steps) + " version=" + to_string(journal.version()) + " facilities=" + to_string(registry.count()) + " budget=" + to_string(state.budget));
}
