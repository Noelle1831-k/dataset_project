"use strict";
const { LexError } = require("./lexer");
const TOP_KEYS = ["profit", "revenue", "sold", "quality", "price"];

function menuValue(item, key) {
  if (key === "profit") return item.revenue - item.foodCost;
  if (key === "revenue") return item.revenue;
  if (key === "sold") return item.sold;
  if (key === "quality") return item.quality;
  if (key === "price") return item.price;
  throw new LexError("BAD_ARG");
}

function topMenu(menu, key, limit) {
  if (!TOP_KEYS.includes(key) || limit < 1) throw new LexError("BAD_ARG");
  const ranked = menu.slice().sort((left, right) => {
    const delta = menuValue(right, key) - menuValue(left, key);
    if (delta !== 0) return delta;
    return left.id < right.id ? -1 : 1;
  });
  return ranked.slice(0, limit).map((item) => [item.id, menuValue(item, key)]);
}

function filterMenu(menu, low, high) {
  if (low > high) throw new LexError("RANGE");
  return menu.filter((item) => item.price >= low && item.price <= high)
    .map((item) => item.id).sort();
}

function filterStaff(staff, low, high) {
  if (low > high) throw new LexError("RANGE");
  return staff.filter((item) => item.skill >= low && item.skill <= high)
    .map((item) => item.id).sort();
}

module.exports = { TOP_KEYS, menuValue, topMenu, filterMenu, filterStaff };
