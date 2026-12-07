"use strict";

const { lowerAscii } = require("./parser");

function compareItems(a, b, key) {
  if (key === "name") {
    const left = lowerAscii(a.name);
    const right = lowerAscii(b.name);
    if (left !== right) {
      return left < right ? -1 : 1;
    }
    return a.itemId - b.itemId;
  }
  if (key === "value") {
    const left = a.total();
    const right = b.total();
    if (left !== right) {
      return left > right ? -1 : 1;
    }
    return a.itemId - b.itemId;
  }
  if (key === "qty") {
    if (a.qty !== b.qty) {
      return a.qty > b.qty ? -1 : 1;
    }
    return a.itemId - b.itemId;
  }
  if (key === "expires") {
    if (a.expires !== b.expires) {
      return a.expires < b.expires ? -1 : 1;
    }
    return a.itemId - b.itemId;
  }
  return a.itemId - b.itemId;
}

function sortItems(items, key) {
  const ordered = items.slice();
  ordered.sort((a, b) => compareItems(a, b, key));
  return ordered;
}

function topK(items, limit) {
  const out = [];
  for (let i = 0; i < items.length; i += 1) {
    if (out.length >= limit) {
      break;
    }
    out.push(items[i]);
  }
  return out;
}

function bestItem(items) {
  if (items.length === 0) {
    return undefined;
  }
  let best = items[0];
  for (let i = 1; i < items.length; i += 1) {
    const item = items[i];
    if (item.total() > best.total()) {
      best = item;
      continue;
    }
    if (item.total() === best.total() && item.itemId < best.itemId) {
      best = item;
    }
  }
  return best;
}

module.exports = { compareItems, sortItems, topK, bestItem };
