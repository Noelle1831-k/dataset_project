"use strict";

const { productProfit } = require("./store");
const { topProducts } = require("./ranking");

function medianPrice(products) {
  if (products.length === 0) {
    return 0;
  }
  const prices = [];
  for (const product of products) {
    prices.push(product.price);
  }
  prices.sort((a, b) => a - b);
  const middle = Math.floor(prices.length / 2);
  if (prices.length % 2 === 1) {
    return prices[middle];
  }
  return Math.floor((prices[middle - 1] + prices[middle]) / 2);
}

function aggregate(store) {
  const products = store.products;
  let totalStock = 0;
  let totalSold = 0;
  let totalRevenue = 0;
  let totalProfit = 0;
  let totalPrice = 0;
  for (const product of products) {
    totalStock += product.stock;
    totalSold += product.sold;
    totalRevenue += product.revenue;
    totalProfit += productProfit(product);
    totalPrice += product.price;
  }
  let meanPrice = 0;
  if (products.length > 0) {
    meanPrice = Math.floor(totalPrice / products.length);
  }
  const ranked = topProducts(store, 1, "*");
  const top = ranked.length > 0 ? ranked[0][0].id : "-";
  return {
    products: products.length,
    stock: totalStock,
    sold: totalSold,
    revenue: totalRevenue,
    profit: totalProfit,
    cash: store.cash,
    fees: store.fees,
    meanPrice,
    medianPrice: medianPrice(products),
    top,
  };
}

function formatStats(store) {
  const data = aggregate(store);
  return "STATS products=" + data.products + " stock=" + data.stock +
    " sold=" + data.sold + " revenue=" + data.revenue +
    " profit=" + data.profit + " cash=" + data.cash +
    " fees=" + data.fees + " mean_price=" + data.meanPrice +
    " median_price=" + data.medianPrice + " top=" + data.top;
}

module.exports = { medianPrice, aggregate, formatStats };
