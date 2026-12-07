"use strict";

const { averagePrice, cogsFor, countInStock, inventoryValue, totalUnits } =
  require("./query");
const { leader } = require("./ranking");

const STATS_ORDER = [
  "turns", "cash", "awareness", "products", "in_stock", "stock", "sold",
  "revenue", "cogs", "gross_profit", "overhead", "marketing", "net",
  "inventory_value", "avg_price", "best_sku"
];

function summarize(store, products) {
  let sold = 0;
  let revenue = 0;
  for (let i = 0; i < products.length; i += 1) {
    sold += products[i].sold;
    revenue += products[i].revenue;
  }
  const cogs = cogsFor(products);
  const gross = revenue - cogs;
  const net = gross - store.overheadPaid - store.marketingSpent;
  return {
    turns: store.turn,
    cash: store.cash,
    awareness: store.awareness,
    products: products.length,
    in_stock: countInStock(products),
    stock: totalUnits(products),
    sold: sold,
    revenue: revenue,
    cogs: cogs,
    gross_profit: gross,
    overhead: store.overheadPaid,
    marketing: store.marketingSpent,
    net: net,
    inventory_value: inventoryValue(products),
    avg_price: averagePrice(products)
  };
}

function bestSku(products) {
  const champion = leader(products);
  if (champion === null) {
    return -1;
  }
  return champion.sku;
}

function statsLines(store, products) {
  const values = summarize(store, products);
  values.best_sku = bestSku(products);
  const lines = [];
  for (let i = 0; i < STATS_ORDER.length; i += 1) {
    const key = STATS_ORDER[i];
    lines.push("STATS " + key + " " + values[key]);
  }
  return lines;
}

module.exports = { STATS_ORDER, summarize, bestSku, statsLines };
