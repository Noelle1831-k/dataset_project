const { MODES } = require("./parser");
const { effectiveTime, orderedRoutes } = require("./store");

function stats(store, scope) {
  const routes = [];
  const all = orderedRoutes(store);
  for (let i = 0; i < all.length; i += 1) {
    if (scope === "ALL" || all[i].mode === scope) {
      routes.push(all[i]);
    }
  }
  const count = routes.length;
  let totalDistance = 0;
  let totalDuration = 0;
  let totalCost = 0;
  let minDuration = 0;
  let maxDuration = 0;
  let fastestId = "-";
  let fastestEff = 0;
  let cheapestId = "-";
  let cheapestCost = 0;
  for (let i = 0; i < routes.length; i += 1) {
    const route = routes[i];
    totalDistance += route.distance;
    totalDuration += route.duration;
    totalCost += route.cost;
    const effective = effectiveTime(route);
    if (minDuration === 0 || route.duration < minDuration) {
      minDuration = route.duration;
    }
    if (route.duration > maxDuration) {
      maxDuration = route.duration;
    }
    if (fastestId === "-" || effective < fastestEff) {
      fastestId = route.id;
      fastestEff = effective;
    } else if (effective === fastestEff && route.id < fastestId) {
      fastestId = route.id;
      fastestEff = effective;
    }
    if (cheapestId === "-" || route.cost < cheapestCost) {
      cheapestId = route.id;
      cheapestCost = route.cost;
    } else if (route.cost === cheapestCost && route.id < cheapestId) {
      cheapestId = route.id;
      cheapestCost = route.cost;
    }
  }
  const meanDuration = count > 0 ? Math.floor(totalDuration / count) : 0;
  const meanCost = count > 0 ? Math.floor(totalCost / count) : 0;
  const lines = ["STATS " + scope + " " + String(count)];
  lines.push("TOTAL_DISTANCE " + String(totalDistance));
  lines.push("TOTAL_DURATION " + String(totalDuration));
  lines.push("TOTAL_COST " + String(totalCost));
  lines.push("MEAN_DURATION " + String(meanDuration));
  lines.push("MEAN_COST " + String(meanCost));
  lines.push("MIN_DURATION " + String(minDuration));
  lines.push("MAX_DURATION " + String(maxDuration));
  lines.push("FASTEST " + fastestId + " " + String(fastestEff));
  lines.push("CHEAPEST " + cheapestId + " " + String(cheapestCost));
  return lines;
}

module.exports = { stats, MODES };
