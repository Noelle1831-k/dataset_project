"use strict";

const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  let totalRegistered = 0;
  let totalRemoved = 0;

  function add(article) {
    if (items.has(article.hid)) return false;
    items.set(article.hid, article);
    totalRegistered += 1;
    return true;
  }

  function forceAdd(article) {
    items.set(article.hid, article);
    totalRegistered += 1;
  }

  function get(hid) {
    const found = items.get(hid);
    return found === undefined ? null : found;
  }

  function has(hid) {
    return items.has(hid);
  }

  function remove(hid) {
    if (!items.has(hid)) return null;
    const article = items.get(hid);
    items.delete(hid);
    totalRemoved += 1;
    return article;
  }

  function all() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function byCategory(cat) {
    const out = [];
    for (const article of items.values()) {
      if (cat === null || cat === undefined || article.cat === cat) out.push(article);
    }
    return out;
  }

  function categoryCensus() {
    const census = {};
    for (const article of items.values()) {
      census[article.cat] = (census[article.cat] || 0) + 1;
    }
    return census;
  }

  function heatTotal(pool) {
    const list = pool === undefined || pool === null ? all() : pool;
    let total = 0;
    for (const article of list) total += domain.computeHeat(article);
    return total;
  }

  function readTotal() {
    let total = 0;
    for (const article of items.values()) total += article.reads;
    return total;
  }

  return {
    add, forceAdd, get, has, remove, all, count, byCategory, categoryCensus, heatTotal, readTotal,
    stats: () => ({ totalRegistered, totalRemoved })
  };
}

module.exports = { createRegistry };
