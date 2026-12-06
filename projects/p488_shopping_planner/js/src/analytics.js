"use strict";

const parser = require("./parser");
const store = require("./store");

function lineDiscount(item) {
  if (item.qty < 5) {
    return 0;
  }
  return Math.floor((item.qty * item.price * 5) / 100);
}

function handleTotal(tokens) {
  if (tokens.length !== 2) {
    console.log("ERR ARG");
    return;
  }
  const listId = parser.requireInt(tokens[1], 1, 1000000);
  if (listId === null) {
    return;
  }
  if (store.findList(listId) === null) {
    console.log("ERR NO_LIST");
    return;
  }
  let lines = 0;
  let qtySum = 0;
  let subtotal = 0;
  let discount = 0;
  for (const entry of store.db.items) {
    if (entry.list_id !== listId || entry.done !== 0) {
      continue;
    }
    lines += 1;
    qtySum += entry.qty;
    subtotal += entry.qty * entry.price;
    discount += lineDiscount(entry);
  }
  const payable = subtotal - discount;
  console.log(["TOTAL", listId, lines, qtySum, subtotal, discount, payable].join(" "));
}

function handleStats(tokens) {
  if (tokens.length !== 2) {
    console.log("ERR ARG");
    return;
  }
  const listId = parser.requireInt(tokens[1], 1, 1000000);
  if (listId === null) {
    return;
  }
  if (store.findList(listId) === null) {
    console.log("ERR NO_LIST");
    return;
  }
  const entries = store.itemsOfList(listId);
  const total = entries.length;
  let checked = 0;
  const prices = [];
  const cats = {};
  for (const entry of entries) {
    if (entry.done === 1) {
      checked += 1;
    }
    prices.push(entry.price);
    cats[entry.category] = 1;
  }
  prices.sort((left, right) => left - right);
  let low = 0;
  let median = 0;
  let high = 0;
  let average = 0;
  if (total > 0) {
    low = prices[0];
    high = prices[total - 1];
    median = prices[Math.floor((total - 1) / 2)];
    let sum = 0;
    for (const price of prices) {
      sum += price;
    }
    average = Math.floor(sum / total);
  }
  const catsCount = Object.keys(cats).length;
  console.log(
    ["STATS", listId, total, checked, total - checked, catsCount, low, median, high, average].join(" ")
  );
}

module.exports = { lineDiscount, handleTotal, handleStats };
