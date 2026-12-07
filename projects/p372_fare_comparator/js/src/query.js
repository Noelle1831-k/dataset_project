const parser = require("./parser");

function filterMode(items, mode) {
  if (mode === null || mode === "ALL") {
    return items.slice();
  }
  return items.filter((item) => item.mode === mode);
}

function byId(a, b) {
  if (a.id < b.id) {
    return -1;
  }
  return a.id > b.id ? 1 : 0;
}

function visiblePlans(store, mode) {
  const plans = filterMode(store.allPlans(), mode);
  plans.sort(byId);
  return plans;
}

function visibleTrips(store) {
  const trips = store.allTrips();
  trips.sort(byId);
  return trips;
}

function findTrip(store, tripId) {
  if (tripId === null || tripId === undefined) {
    return null;
  }
  return store.getTrip(tripId);
}

function modeCounts(plans) {
  const counts = { PUBLIC: 0, RIDESHARE: 0, TAXI: 0 };
  for (const plan of plans) {
    counts[plan.mode] += 1;
  }
  return counts;
}

function parseStatsMode(tokens) {
  if (tokens.length === 1) {
    return { mode: null, error: null };
  }
  if (tokens.length !== 2) {
    return { error: "ARGS" };
  }
  const mode = parser.normalizeMode(tokens[1]);
  if (mode === null) {
    return { error: "MODE" };
  }
  return { mode: mode === "ALL" ? null : mode, error: null };
}

module.exports = { filterMode, visiblePlans, visibleTrips, findTrip, modeCounts, parseStatsMode };
