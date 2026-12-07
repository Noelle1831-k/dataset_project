#include "common.hpp"

using namespace std;
using namespace engine;

Trip OperationEngine::registerTrip(const string &id, const string &dest, i64 days,
                                   i64 budget, const string &mode) {
  if (registry.has(id)) {
    throw Problem("DUP");
  }
  Trip trip = buildTrip(id, dest, days, budget, mode);
  journal.record(id, false, Trip());
  registry.add(trip);
  return trip;
}

Trip OperationEngine::updateTrip(const string &id, i64 days, i64 budget) {
  Trip *found = registry.find(id);
  if (found == nullptr) {
    throw Problem("NOTFOUND");
  }
  if (found->mode != MODE_PLANNED) {
    throw Problem("POLICY");
  }
  Trip before = found->clone();
  Trip revised = buildTrip(id, found->dest, days, budget, found->mode);
  journal.record(id, true, before);
  registry.put(revised);
  return revised;
}

Trip OperationEngine::removeTrip(const string &id) {
  Trip *found = registry.find(id);
  if (found == nullptr) {
    throw Problem("NOTFOUND");
  }
  if (found->mode != MODE_PLANNED) {
    throw Problem("POLICY");
  }
  Trip before = found->clone();
  journal.record(id, true, before);
  registry.remove(id);
  return before;
}

i64 OperationEngine::rollback(i64 count) { return journal.rollback(count, registry); }
