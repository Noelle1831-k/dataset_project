"use strict";

const { netProfit } = require("./domain");
const { renderStore, renderTotal } = require("./metrics");
const { compareIds } = require("./registry");

function inventoryLines(store) {
  const names = Object.keys(store.items).sort();
  const lines = [];
  for (const name of names) {
    const item = store.items[name];
    lines.push(`ITEM ${store.sid} SKU=${name} QTY=${item.qty} ` +
      `COST=${item.avgCost} PRICE=${item.price}`);
  }
  return lines;
}

function regionReport(reg, region) {
  let matched = 0;
  for (const store of reg.ordered()) {
    if (store.region === region) matched += 1;
  }
  const lines = [`FILTER REGION=${region} COUNT=${matched}`];
  for (const store of reg.ordered()) {
    if (store.region === region) lines.push(renderStore(store));
  }
  lines.push(renderTotal(reg));
  return lines;
}

function rankReport(reg, limit) {
  const stores = reg.ordered().map((store) => store);
  stores.sort((a, b) => {
    const netDiff = netProfit(b) - netProfit(a);
    if (netDiff !== 0) return netDiff;
    const revenueDiff = b.revenue - a.revenue;
    if (revenueDiff !== 0) return revenueDiff;
    return compareIds(a.sid, b.sid);
  });
  const picked = stores.slice(0, limit);
  const lines = [`LEADERBOARD COUNT=${picked.length}`];
  picked.forEach((store, index) => {
    lines.push(`RANK ${index + 1} ID=${store.sid} NET=${netProfit(store)} ` +
      `REVENUE=${store.revenue}`);
  });
  return lines;
}

function allReport(reg) {
  const lines = reg.ordered().map((store) => renderStore(store));
  lines.push(renderTotal(reg));
  return lines;
}

module.exports = { inventoryLines, regionReport, rankReport, allReport };
