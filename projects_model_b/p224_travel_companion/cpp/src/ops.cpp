#include "common.hpp"

using namespace std;

namespace engine {

TripPatch::TripPatch()
    : has_dist(false),
      has_mins(false),
      has_budget(false),
      has_route(false),
      has_status(false),
      dist(0),
      mins(0),
      budget(0) {}

bool TripPatch::empty() const {
  return !has_dist && !has_mins && !has_budget && !has_route && !has_status;
}

OperationEngine::OperationEngine(Registry &reg, JournalLog &log)
    : registry(&reg), journal(&log) {}

StatusCode OperationEngine::register_trip(i64 id, const string &name, const string &route,
                                          i64 dist, i64 mins, i64 budget, Trip &out,
                                          string &err) {
  if (registry->has(id)) {
    err = "DUP_ID";
    return ST_BAD_ARG;
  }
  const StatusCode status = dom_build(id, name, route, dist, mins, budget, kActive, out, err);
  if (status != ST_OK) {
    return status;
  }
  registry->add(out);
  journal->record_add(out);
  return ST_OK;
}

StatusCode OperationEngine::update_trip(i64 id, const TripPatch &patch, Trip &out,
                                        string &err) {
  const Trip *current = registry->get(id);
  if (current == NULL) {
    err = "NOT_FOUND";
    return ST_NOT_FOUND;
  }
  if (!dom_open(*current)) {
    err = "CLOSED";
    return ST_BAD_ARG;
  }
  if (patch.empty()) {
    err = "NO_FIELDS";
    return ST_BAD_ARG;
  }
  const Trip before = *current;
  const i64 dist = patch.has_dist ? patch.dist : before.dist;
  const i64 mins = patch.has_mins ? patch.mins : before.mins;
  const i64 budget = patch.has_budget ? patch.budget : before.budget;
  const string route = patch.has_route ? patch.route : before.route;
  string target = before.status;
  if (patch.has_status) {
    const StatusCode move = dom_transition(before.status, patch.status, target, err);
    if (move != ST_OK) {
      return move;
    }
  }
  const StatusCode range = dom_check(dist, mins, budget, err);
  if (range != ST_OK) {
    return range;
  }
  const StatusCode build = dom_build(id, before.name, route, dist, mins, budget, target, out, err);
  if (build != ST_OK) {
    return build;
  }
  registry->replace(out);
  journal->record_patch(before, out);
  return ST_OK;
}

StatusCode OperationEngine::remove_trip(i64 id, Trip &out, string &err) {
  const Trip *current = registry->get(id);
  if (current == NULL) {
    err = "NOT_FOUND";
    return ST_NOT_FOUND;
  }
  if (!dom_open(*current)) {
    err = "CLOSED";
    return ST_BAD_ARG;
  }
  registry->drop(id, out);
  journal->record_del(out);
  return ST_OK;
}

void OperationEngine::invert(const JournalEntry &entry) {
  if (entry.kind == "ADD") {
    Trip evicted;
    registry->drop(entry.id, evicted);
    return;
  }
  if (entry.kind == "DEL") {
    if (entry.has_before) {
      registry->add(entry.before);
    }
    return;
  }
  if (entry.kind == "PATCH" && entry.has_before) {
    registry->replace(entry.before);
  }
}

size_t OperationEngine::rollback(i64 steps) {
  i64 applied = 0;
  while (applied < steps) {
    JournalEntry entry;
    if (!journal->pop(entry)) {
      break;
    }
    invert(entry);
    applied += 1;
  }
  return static_cast<size_t>(applied);
}

StatusCode OperationEngine::touch_score(i64 id, Trip &out, string &err) {
  const Trip *current = registry->get(id);
  if (current == NULL) {
    err = "NOT_FOUND";
    return ST_NOT_FOUND;
  }
  out = *current;
  out.score = dom_score(out.dist, out.mins, out.budget);
  registry->replace(out);
  return ST_OK;
}

}  // namespace engine
