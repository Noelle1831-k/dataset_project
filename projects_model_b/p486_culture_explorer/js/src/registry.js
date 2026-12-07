"use strict";
const { makeItem } = require("./domain");

function createRegistry() {
  const items = new Map();
  function add(item) {
    if (items.has(item.id)) {
      return false;
    }
    items.set(item.id, item);
    return true;
  }
  function get(id) {
    return items.get(id);
  }
  function remove(id) {
    const item = items.get(id);
    if (item === undefined) {
      return undefined;
    }
    items.delete(id);
    return item;
  }
  function allItems() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }
  function size() {
    return items.size;
  }
  function cultureCount() {
    return new Set(allItems().map((item) => item.culture)).size;
  }
  function snapshot() {
    const image = {};
    for (const item of items.values()) {
      image[item.id] = Object.assign({}, item);
    }
    return image;
  }
  function restore(image) {
    items.clear();
    for (const key of Object.keys(image)) {
      items.set(key, makeItem(image[key]));
    }
  }
  return { add, get, remove, allItems, size, cultureCount, snapshot, restore };
}

module.exports = { createRegistry };
