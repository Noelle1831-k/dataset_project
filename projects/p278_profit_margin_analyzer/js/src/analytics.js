"use strict";

const { orderProducts } = require("./ranking");
const { marginBp, truncDiv } = require("./store");

function aggregate(store, category = null) {
  const items = orderProducts(store, category);
  let totalRevenue = 0;
  let totalCost = 0;
  for (const item of items) {
    totalRevenue += item.revenue;
    totalCost += item.cost;
  }
  const totalProfit = totalRevenue - totalCost;
  return {
    count: items.length,
    revenue: totalRevenue,
    cost: totalCost,
    profit: totalProfit,
    margin: marginBp(totalRevenue, totalCost),
    avgRevenue: truncDiv(totalRevenue, items.length),
    avgCost: truncDiv(totalCost, items.length),
    avgProfit: truncDiv(totalProfit, items.length),
    best: items.length > 0 ? items[0].pid : "-",
    worst: items.length > 0 ? items[items.length - 1].pid : "-",
  };
}

function reportLines(store, category = null) {
  const stats = aggregate(store, category);
  const summary = "OK REPORT " + [
    stats.count,
    stats.revenue,
    stats.cost,
    stats.profit,
    stats.margin,
  ].join(" ");
  const detail = "STATS " + [
    "avg_revenue=" + stats.avgRevenue,
    "avg_cost=" + stats.avgCost,
    "avg_profit=" + stats.avgProfit,
    "best=" + stats.best,
    "worst=" + stats.worst,
  ].join(" ");
  return [summary, detail];
}

module.exports = { aggregate, reportLines };
