"use strict";

const CATEGORIES = ["product", "service", "subscription", "other"];
const MAX_MONEY = 1000000000;

function validWord(value) {
  return Boolean(value) && value.length <= 32 && !value.includes("=") && !value.includes(":");
}

function buildSource(sourceId, name, category, target) {
  if (!validWord(sourceId) || !validWord(name)) throw new Error("word");
  if (!CATEGORIES.includes(category)) throw new Error("category");
  if (!Number.isInteger(target) || target < 0 || target > MAX_MONEY) throw new Error("target");
  return { sourceId, name, category, target, revenue: 0 };
}

function cloneSource(item) {
  return {
    sourceId: item.sourceId,
    name: item.name,
    category: item.category,
    target: item.target,
    revenue: item.revenue,
  };
}

function attainmentBps(item) {
  if (item.target <= 0) return 0;
  return Math.floor((item.revenue * 10000) / item.target);
}

function isOverTarget(item) {
  return item.revenue >= item.target;
}

module.exports = { CATEGORIES, MAX_MONEY, buildSource, cloneSource, attainmentBps, isOverTarget };
