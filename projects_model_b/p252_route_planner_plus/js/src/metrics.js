"use strict";
// Integer rollup statistics and canonical report formatting.

const { MODE_ORDER, travelMinutes, routeScore } = require("./domain");

function evaluateMetrics(routes) {
  if (routes.length === 0) {
    return { count: 0, minutesTotal: 0, minutesMean: 0, minutesMedian: 0,
      minutesP95: 0, costTotal: 0, scoreMin: 0, scoreMax: 0, byMode: [] };
  }
  const minutes = routes.map((route) => travelMinutes(route)).sort((a, b) => a - b);
  const scores = routes.map((route) => routeScore(route));
  let minutesTotal = 0;
  for (const value of minutes) {
    minutesTotal += value;
  }
  let costTotal = 0;
  let scoreMin = scores[0];
  let scoreMax = scores[0];
  for (let index = 0; index < routes.length; index += 1) {
    costTotal += routes[index].cost;
    scoreMin = Math.min(scoreMin, scores[index]);
    scoreMax = Math.max(scoreMax, scores[index]);
  }
  const byMode = [];
  for (const mode of MODE_ORDER) {
    const group = routes.filter((route) => route.mode === mode);
    if (group.length === 0) {
      continue;
    }
    const groupMinutes = group.reduce((sum, route) => sum + travelMinutes(route), 0);
    const groupCost = group.reduce((sum, route) => sum + route.cost, 0);
    byMode.push({ mode, count: group.length, minutes: groupMinutes, cost: groupCost });
  }
  const count = minutes.length;
  return { count, minutesTotal, minutesMean: Math.floor(minutesTotal / count),
    minutesMedian: minutes[Math.floor((count - 1) / 2)],
    minutesP95: minutes[Math.floor((95 * (count - 1)) / 100)],
    costTotal, scoreMin, scoreMax, byMode };
}

function renderReport(stats) {
  const lines = ["REPORT count=" + stats.count + " minutes_total=" + stats.minutesTotal +
    " minutes_mean=" + stats.minutesMean + " minutes_median=" + stats.minutesMedian +
    " minutes_p95=" + stats.minutesP95 + " cost_total=" + stats.costTotal +
    " score_min=" + stats.scoreMin + " score_max=" + stats.scoreMax];
  for (const entry of stats.byMode) {
    lines.push("MODE " + entry.mode + " count=" + entry.count +
      " minutes=" + entry.minutes + " cost=" + entry.cost);
  }
  return lines.join("\n");
}

module.exports = { evaluateMetrics, renderReport };
