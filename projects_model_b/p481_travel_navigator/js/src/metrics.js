"use strict";

function evaluateMetrics(routes) {
  let totalMinutes = 0;
  let totalKm = 0;
  let totalCost = 0;
  const minutes = [];
  for (const route of routes) {
    totalMinutes += route.minutes;
    totalKm += route.km;
    totalCost += route.cost;
    minutes.push(route.minutes);
  }
  const ordered = minutes.slice().sort((left, right) => left - right);
  const count = routes.length;
  const mean = count ? Math.floor(totalMinutes / count) : 0;
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)] || 0;
  } else if (count) {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  let p90 = 0;
  if (count) {
    const rank = Math.max(0, Math.min(
      Math.floor((9 * count + 9) / 10) - 1, count - 1
    ));
    p90 = ordered[rank];
  }
  return {
    count, totalMinutes, totalKm, totalCost, mean, median, p90,
    min: ordered.length ? ordered[0] : 0,
    max: ordered.length ? ordered[ordered.length - 1] : 0,
  };
}

function renderRoute(prefix, route) {
  return `${prefix} id=${route.id} from=${route.src} to=${route.dst} `
    + `mode=${route.mode} minutes=${route.minutes} km=${route.km} `
    + `cost=${route.cost} safety=${route.safety}`;
}

function renderStats(routes) {
  const stats = evaluateMetrics(routes);
  return `STATS count=${stats.count} total_minutes=${stats.totalMinutes} `
    + `total_km=${stats.totalKm} total_cost=${stats.totalCost} `
    + `mean_minutes=${stats.mean} median_minutes=${stats.median} `
    + `p90_minutes=${stats.p90} min_minutes=${stats.min} max_minutes=${stats.max}`;
}

function renderPlan(src, dst, legs) {
  const stats = evaluateMetrics(legs);
  const lines = [
    `OK PLAN from=${src} to=${dst} minutes=${stats.totalMinutes} `
      + `km=${stats.totalKm} cost=${stats.totalCost} hops=${legs.length}`,
  ];
  legs.forEach((route, index) => {
    lines.push(
      `LEG ${index + 1} id=${route.id} from=${route.src} to=${route.dst} `
      + `mode=${route.mode} minutes=${route.minutes} km=${route.km} `
      + `cost=${route.cost} safety=${route.safety}`
    );
  });
  lines.push(renderStats(legs));
  return lines;
}

module.exports = { evaluateMetrics, renderRoute, renderStats, renderPlan };
