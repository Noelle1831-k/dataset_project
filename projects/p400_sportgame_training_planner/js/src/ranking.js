"use strict";

function compareItems(a, b) {
  const tonnageA = a.tonnage();
  const tonnageB = b.tonnage();
  if (tonnageA !== tonnageB) {
    return tonnageB - tonnageA;
  }
  const costA = a.cost();
  const costB = b.cost();
  if (costA !== costB) {
    return costB - costA;
  }
  return a.itemId - b.itemId;
}

function orderedItems(store) {
  const ordered = [];
  for (let index = 0; index < store.items.length; index += 1) {
    ordered.push(store.items[index]);
  }
  ordered.sort(compareItems);
  return ordered;
}

function renderTop(store, limit) {
  const ordered = orderedItems(store);
  let bound = limit;
  if (bound > ordered.length) {
    bound = ordered.length;
  }
  const lines = [];
  let pos = 1;
  while (pos <= bound) {
    const item = ordered[pos - 1];
    lines.push("RANK " + pos + " " + item.itemId + " " + item.name + " " + item.tonnage());
    pos += 1;
  }
  if (lines.length === 0) {
    lines.push("EMPTY");
  }
  return lines;
}

function rankOf(store, itemId) {
  const ordered = orderedItems(store);
  let pos = 0;
  while (pos < ordered.length) {
    if (ordered[pos].itemId === itemId) {
      return pos + 1;
    }
    pos += 1;
  }
  return 0;
}

function topTonnages(store, limit) {
  const ordered = orderedItems(store);
  const values = [];
  const bound = Math.min(limit, ordered.length);
  for (let index = 0; index < bound; index += 1) {
    values.push(ordered[index].tonnage());
  }
  return values;
}

module.exports = { compareItems, orderedItems, renderTop, rankOf, topTonnages };
