"use strict";

function median(values) {
  const ordered = [...values].sort((a, b) => a - b);
  const size = ordered.length;
  if (size === 0) return 0;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  const ordered = [...values].sort((a, b) => a - b);
  if (ordered.length === 0) return 0;
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  const index = Math.min(Math.max(rank - 1, 0), ordered.length - 1);
  return ordered[index];
}

function computeMetrics(products) {
  const prices = products.map((item) => item.price);
  const ratings = products.map((item) => item.rating);
  const count = products.length;
  const inStock = products.filter((item) => item.stock > 0).length;
  const totalValue = products.reduce((total, item) => total + item.price * item.stock, 0);
  const priceSum = prices.reduce((total, value) => total + value, 0);
  const ratingSum = ratings.reduce((total, value) => total + value, 0);
  return {
    count,
    in_stock: inStock,
    out_of_stock: count - inStock,
    avg_price: count === 0 ? 0 : Math.floor(priceSum / count),
    median_price: median(prices),
    p90_price: percentile(prices, 90),
    avg_rating: count === 0 ? 0 : Math.floor(ratingSum / count),
    total_value: totalValue,
  };
}

function renderReport(products) {
  const values = computeMetrics(products);
  const keys = [
    "count", "in_stock", "out_of_stock", "avg_price", "median_price",
    "p90_price", "avg_rating", "total_value",
  ];
  const labels = {
    count: "COUNT", in_stock: "IN_STOCK", out_of_stock: "OUT_OF_STOCK",
    avg_price: "AVG_PRICE", median_price: "MEDIAN_PRICE", p90_price: "P90_PRICE",
    avg_rating: "AVG_RATING", total_value: "TOTAL_VALUE",
  };
  return keys.map((key) => `${labels[key]} ${values[key]}`);
}

module.exports = { median, percentile, computeMetrics, renderReport };
