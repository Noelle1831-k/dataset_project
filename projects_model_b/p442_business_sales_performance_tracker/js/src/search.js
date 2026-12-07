"use strict";
const { ANY, CLOSED } = require("./domain");

function compareIdentity(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function matches(sale, region, status, low, high) {
  if (region !== ANY && sale.region !== region) return false;
  if (status !== ANY && sale.status !== status) return false;
  if (sale.amount < low || sale.amount > high) return false;
  return true;
}

function filterSales(registry, region, status, low, high) {
  const chosen = [];
  for (const sale of registry.allRecords()) {
    if (!matches(sale, region, status, low, high)) continue;
    chosen.push(sale);
  }
  return chosen.sort(compareIdentity);
}

function leaderboardRows(registry, limit) {
  const totals = new Map();
  for (const sale of registry.allRecords()) {
    if (sale.status !== CLOSED) continue;
    const prior = totals.get(sale.rep) || { revenue: 0, deals: 0 };
    totals.set(sale.rep, { revenue: prior.revenue + sale.amount, deals: prior.deals + 1 });
  }
  const ordered = Array.from(totals.entries()).sort((left, right) => {
    if (right[1].revenue !== left[1].revenue) return right[1].revenue - left[1].revenue;
    return left[0] < right[0] ? -1 : (left[0] > right[0] ? 1 : 0);
  });
  return ordered.slice(0, limit).map(([rep, values]) => ({ rep, revenue: values.revenue, deals: values.deals }));
}

module.exports = { filterSales, leaderboardRows };
