"use strict";

function newStore() {
  return {
    width: 0,
    height: 0,
    ready: false,
    items: new Map(),
    history: [],
  };
}

function resetCanvas(store, width, height) {
  store.width = width;
  store.height = height;
  store.ready = true;
  store.items.clear();
  store.history.length = 0;
}

function copyItem(item) {
  return {
    id: item.id, layer: item.layer, x: item.x, y: item.y, w: item.w, h: item.h,
    color: item.color, brush: item.brush, size: item.size,
    opacity: item.opacity, blend: item.blend,
  };
}

function findItem(store, ident) {
  const item = store.items.get(ident);
  return item === undefined ? null : item;
}

function insertItem(store, item) {
  if (store.items.has(item.id)) {
    return false;
  }
  store.items.set(item.id, copyItem(item));
  return true;
}

function replaceItem(store, item) {
  store.items.set(item.id, copyItem(item));
}

function removeItem(store, ident) {
  if (!store.items.has(ident)) {
    return null;
  }
  const item = store.items.get(ident);
  store.items.delete(ident);
  return item;
}

function sortedIds(store) {
  return Array.from(store.items.keys()).sort();
}

function allItems(store) {
  return sortedIds(store).map((ident) => store.items.get(ident));
}

function clippedArea(store, item) {
  const left = Math.max(0, item.x);
  const top = Math.max(0, item.y);
  const right = Math.min(store.width, item.x + item.w);
  const bottom = Math.min(store.height, item.y + item.h);
  const width = right - left;
  const height = bottom - top;
  if (width <= 0 || height <= 0) {
    return 0;
  }
  return width * height;
}

function strokeWeight(store, item) {
  return clippedArea(store, item) * item.opacity;
}

module.exports = {
  newStore, resetCanvas, copyItem, findItem, insertItem, replaceItem,
  removeItem, sortedIds, allItems, clippedArea, strokeWeight,
};
