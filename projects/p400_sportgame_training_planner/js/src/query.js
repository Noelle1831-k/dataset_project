"use strict";

function filterItems(store, minCost) {
  const picked = [];
  for (let index = 0; index < store.items.length; index += 1) {
    const item = store.items[index];
    if (item.cost() >= minCost) {
      picked.push(item);
    }
  }
  return picked;
}

function renderList(store, minCost) {
  const picked = filterItems(store, minCost);
  if (picked.length === 0) {
    return ["EMPTY"];
  }
  const lines = [];
  for (let index = 0; index < picked.length; index += 1) {
    lines.push(picked[index].render());
  }
  return lines;
}

function scanNames(store, prefix) {
  const hits = [];
  let index = 0;
  while (index < store.items.length) {
    const item = store.items[index];
    if (item.name.startsWith(prefix)) {
      hits.push(item.itemId);
    }
    index += 1;
  }
  return hits;
}

function heaviest(store) {
  let best = null;
  for (let index = 0; index < store.items.length; index += 1) {
    const item = store.items[index];
    if (best === null) {
      best = item;
      continue;
    }
    if (item.tonnage() > best.tonnage()) {
      best = item;
    } else if (item.tonnage() === best.tonnage() && item.itemId < best.itemId) {
      best = item;
    }
  }
  return best;
}

module.exports = { filterItems, renderList, scanNames, heaviest };
