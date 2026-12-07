"use strict";
// Predicate filtering, multi-key ranking and plan rendering helpers.

const { routeScore, renderRoute } = require("./domain");

function selectRoutes(routes, budget, mode, maxdistance, maxtraffic, limit) {
  const eligible = [];
  for (const route of routes) {
    if (route.cost > budget || (mode !== null && route.mode !== mode)) {
      continue;
    }
    if (route.distance > maxdistance || route.traffic > maxtraffic) {
      continue;
    }
    eligible.push(route);
  }
  eligible.sort((left, right) => {
    const byScore = routeScore(left) - routeScore(right);
    if (byScore !== 0) {
      return byScore;
    }
    return left.rid < right.rid ? -1 : (left.rid > right.rid ? 1 : 0);
  });
  return { eligibleCount: eligible.length, chosen: eligible.slice(0, limit) };
}

function renderPlan(eligibleCount, chosen, budget) {
  const lines = [`PLAN eligible=${eligibleCount} shown=${chosen.length} budget=${budget}`];
  for (let index = 0; index < chosen.length; index += 1) {
    lines.push(renderRoute(chosen[index], index + 1));
  }
  return lines.join("\n");
}

module.exports = { selectRoutes, renderPlan };
