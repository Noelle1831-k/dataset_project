const parser = require("./parser");
const query = require("./query");
const analytics = require("./analytics");

function compare(store, tripId, mode, limit) {
  if (!parser.validId(tripId)) {
    return { error: "ID" };
  }
  const trip = query.findTrip(store, tripId);
  if (trip === null || trip === undefined) {
    return { error: "TRIP_NOT_FOUND" };
  }
  const plans = query.visiblePlans(store, mode);
  if (plans.length === 0) {
    return { error: "NO_PLANS" };
  }
  const rows = [];
  for (const plan of plans) {
    rows.push({ id: plan.id, mode: plan.mode, total: analytics.computeTotal(plan, trip) });
  }
  rows.sort((a, b) => (a.total - b.total) || (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
  return { rows: rows.slice(0, Math.min(limit, parser.MAX_LIMIT)), error: null };
}

function ranksWithTies(rows) {
  const ranks = [];
  let lastTotal = null;
  let rank = 0;
  for (let i = 0; i < rows.length; i += 1) {
    if (lastTotal === null || rows[i].total !== lastTotal) {
      rank = i + 1;
      lastTotal = rows[i].total;
    }
    ranks.push(rank);
  }
  return ranks;
}

function bestRow(rows) {
  if (rows.length === 0) {
    return null;
  }
  let best = rows[0];
  for (let i = 1; i < rows.length; i += 1) {
    const row = rows[i];
    if (row.total < best.total || (row.total === best.total && row.id < best.id)) {
      best = row;
    }
  }
  return best;
}

module.exports = { compare, ranksWithTies, bestRow };
