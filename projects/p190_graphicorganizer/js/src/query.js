"use strict";

function filterLayer(items, layer) {
  if (layer < 0) {
    return items.slice();
  }
  const selected = [];
  let index = 0;
  while (index < items.length) {
    const item = items[index];
    if (item.layer === layer) {
      selected.push(item);
    }
    index += 1;
  }
  return selected;
}

function listItems(store, layer) {
  return filterLayer(store.ordered(), layer);
}

function countLayer(store, layer) {
  let total = 0;
  for (const item of store.items.values()) {
    if (item.layer === layer) {
      total += 1;
    }
  }
  return total;
}

function containsLabel(store, label) {
  for (const item of store.items.values()) {
    if (item.label === label) {
      return true;
    }
  }
  return false;
}

module.exports = { filterLayer, listItems, countLayer, containsLabel };
