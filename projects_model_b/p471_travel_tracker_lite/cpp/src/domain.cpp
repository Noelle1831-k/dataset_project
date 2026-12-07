#include "common.hpp"

namespace engine {
const i64 SCORE_CAP = 10000;
const i64 SCORE_UNIT = 25;
const i64 DAYS_MIN = 1;
const i64 DAYS_MAX = 45;
const i64 BUDGET_MIN = 0;
const i64 BUDGET_MAX = 60000;
const i64 ID_MIN = 3;
const i64 ID_MAX = 12;
const i64 DEST_MIN = 1;
const i64 DEST_MAX = 20;
const std::string MODE_PAST = "PAST";
const std::string MODE_PLANNED = "PLANNED";

Trip::Trip(const std::string &id, const std::string &place, i64 dayCount, i64 money,
           const std::string &kind) {
  tripId = id;
  dest = place;
  days = dayCount;
  budget = money;
  mode = kind;
  score = computeScore(money, dayCount);
}

Trip Trip::clone() const { return Trip(tripId, dest, days, budget, mode); }

i64 Trip::dailyCost() const { return days > 0 ? budget / days : 0; }

i64 computeScore(i64 budget, i64 days) {
  if (days <= 0) {
    return 0;
  }
  i64 daily = budget / days;
  i64 scaled = daily * SCORE_UNIT;
  return scaled < SCORE_CAP ? scaled : SCORE_CAP;
}

std::string parseMode(const std::string &text) {
  if (text != MODE_PAST && text != MODE_PLANNED) {
    throw Problem("ARG");
  }
  return text;
}

Trip buildTrip(const std::string &id, const std::string &dest, i64 days, i64 budget,
               const std::string &mode) {
  if (mode != MODE_PAST && mode != MODE_PLANNED) {
    throw Problem("ARG");
  }
  if (days < DAYS_MIN || days > DAYS_MAX) {
    throw Problem("RANGE");
  }
  if (budget < BUDGET_MIN || budget > BUDGET_MAX) {
    throw Problem("RANGE");
  }
  return Trip(id, dest, days, budget, mode);
}
}  // namespace engine
