const query = require("./query");

function ceilDiv(value, divisor) {
  return Math.floor((value + divisor - 1) / divisor);
}

function computeTotal(plan, trip) {
  const kilometres = ceilDiv(trip.distance, 1000);
  const minutes = ceilDiv(trip.duration, 60);
  let subtotal = plan.base + plan.perKm * kilometres;
  subtotal += plan.perMin * minutes;
  const discounted = Math.floor(subtotal * (10000 - plan.discount) / 10000);
  return discounted * trip.passengers;
}

function emptyStats(planCount, tripCount) {
  return {
    plans: planCount,
    trips: tripCount,
    quotes: 0,
    minimum: 0,
    maximum: 0,
    total: 0,
    average: 0,
    modes: query.modeCounts([])
  };
}

function summarize(store, mode) {
  const plans = query.visiblePlans(store, mode);
  const trips = query.visibleTrips(store);
  const stats = emptyStats(plans.length, trips.length);
  stats.modes = query.modeCounts(plans);
  if (plans.length === 0 || trips.length === 0) {
    return stats;
  }
  let total = 0;
  let minimum = null;
  let maximum = 0;
  let quotes = 0;
  for (const trip of trips) {
    for (const plan of plans) {
      const fare = computeTotal(plan, trip);
      total += fare;
      quotes += 1;
      if (minimum === null || fare < minimum) {
        minimum = fare;
      }
      if (fare > maximum) {
        maximum = fare;
      }
    }
  }
  stats.quotes = quotes;
  stats.minimum = minimum === null ? 0 : minimum;
  stats.maximum = maximum;
  stats.total = total;
  stats.average = Math.floor(total / quotes);
  return stats;
}

function formatStats(stats) {
  const counts = stats.modes;
  return [
    "PLANS " + stats.plans,
    "TRIPS " + stats.trips,
    "QUOTES " + stats.quotes,
    "MIN " + stats.minimum,
    "MAX " + stats.maximum,
    "TOTAL " + stats.total,
    "AVG " + stats.average,
    "MODES " + counts.PUBLIC + " " + counts.RIDESHARE + " " + counts.TAXI
  ];
}

module.exports = { ceilDiv, computeTotal, summarize, formatStats };
