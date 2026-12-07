"use strict";

const { truncDiv } = require("./domain");

function computeReport(state, registry) {
  const products = registry.products();
  const prices = products.map((product) => product.price).sort((left, right) => left - right);
  let median = 0;
  if (prices.length > 0) {
    const middle = Math.floor(prices.length / 2);
    median = prices.length % 2 === 1 ? prices[middle] : Math.floor((prices[middle - 1] + prices[middle]) / 2);
  }
  const profit = state.profit();
  const margin = state.revenue > 0 ? truncDiv(profit * 10000, state.revenue) : 0;
  let bestSku = "-";
  let bestUnits = 0;
  for (const [sku, units] of Object.entries(state.soldBySku)) {
    if (units > bestUnits || (units === bestUnits && units > 0 && sku < bestSku)) {
      bestSku = sku;
      bestUnits = units;
    }
  }
  return {
    day: state.day, cash: state.cash, stock: registry.totalStock(), revenue: state.revenue,
    profit, margin, sold: state.unitsSold, median, top: bestSku,
  };
}

function renderReport(state, registry) {
  const report = computeReport(state, registry);
  return `REPORT day=${report.day} cash=${report.cash} stock=${report.stock} revenue=${report.revenue} profit=${report.profit} margin_bps=${report.margin} sold=${report.sold} median_price=${report.median} top_sku=${report.top}`;
}

function renderFilter(rows, count) {
  const lines = [`FILTER count=${count}`];
  for (const row of rows) {
    lines.push(`ITEM sku=${row.sku} price=${row.price} stock=${row.stock} sold=${row.sold}`);
  }
  return lines;
}

module.exports = { computeReport, renderReport, renderFilter };
