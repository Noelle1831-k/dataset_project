"use strict";
const { CATEGORIES } = require("./domain");
function summarize(sites) {
  const ratings = sites.map((site) => site.rating).sort((left, right) => left - right);
  const count = ratings.length;
  let total = 0;
  for (const rating of ratings) {
    total += rating;
  }
  const average = count === 0 ? 0 : Math.floor(total / count);
  const median = count === 0 ? 0 : ratings[Math.floor((count - 1) / 2)];
  const p90Index = count === 0 ? 0 : Math.floor((9 * count + 9) / 10) - 1;
  const p90 = count === 0 ? 0 : ratings[p90Index];
  let sumCost = 0;
  for (const site of sites) {
    sumCost += site.cost;
  }
  return { total: count, average, median, p90, sumCost };
}
function categoryCounts(sites) {
  const counts = {};
  for (const name of CATEGORIES) {
    counts[name] = 0;
  }
  for (const site of sites) {
    counts[site.category] += 1;
  }
  return counts;
}
function renderReport(sites) {
  const stats = summarize(sites);
  const counts = categoryCounts(sites);
  const head = `REPORT total=${stats.total} avg_rating=${stats.average} median_rating=${stats.median} p90_rating=${stats.p90} total_cost=${stats.sumCost}`;
  const tail = "CATEGORIES " + CATEGORIES.map((name) => `${name}=${counts[name]}`).join(" ");
  return [head, tail];
}
module.exports = { summarize, categoryCounts, renderReport };
