"use strict";

const { PRODUCTS, PRODUCT_ORDER, gainOf, invested, scoreOf } = require("./domain");

function weightedYield(client) {
  if (client.budget === 0) {
    return 0;
  }
  return Math.floor(gainOf(client) * 10000 / client.budget);
}

function scoreStats(clients) {
  const values = clients.map((client) => scoreOf(client));
  if (values.length === 0) {
    return { count: 0, mean: 0, median: 0, top: 0 };
  }
  values.sort((left, right) => left - right);
  const count = values.length;
  const total = values.reduce((sum, value) => sum + value, 0);
  return {
    count,
    mean: Math.floor(total / count),
    median: values[Math.floor((count - 1) / 2)],
    top: values[count - 1],
  };
}

function renderClientLine(client) {
  return `CLIENT ${client.cid} ${client.risk} ${client.budget} ${scoreOf(client)}`;
}

function renderReport(client) {
  const lines = [
    `REPORT client=${client.cid}`,
    `NAME ${client.name}`,
    `BUDGET ${client.budget}`,
    `INVESTED ${invested(client)}`,
    `FREE ${client.budget - invested(client)}`,
    `RISK ${client.risk}`,
    `GAIN ${gainOf(client)}`,
    `YIELD_BPS ${weightedYield(client)}`,
    `SCORE ${scoreOf(client)}`,
  ];
  PRODUCT_ORDER.forEach((code) => {
    const amount = client.allocations[code];
    if (amount > 0) {
      const gain = Math.floor(amount * PRODUCTS[code].bps / 10000);
      lines.push(`ALLOC ${code} ${amount} ${PRODUCTS[code].bps} ${gain}`);
    }
  });
  lines.push("END");
  return lines;
}

function renderStats(stats) {
  return `STATS count=${stats.count} mean=${stats.mean} median=${stats.median} top=${stats.top}`;
}

module.exports = {
  weightedYield,
  scoreStats,
  renderClientLine,
  renderReport,
  renderStats,
};
