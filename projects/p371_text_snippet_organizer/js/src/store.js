"use strict";

const MAX_SNIPPETS = 64;
const MAX_DESC_LEN = 200;

function makeStore() {
  return { items: {}, order: [], seq: 0 };
}

function makeItem(sid, tag, lang, chars, score, desc) {
  return { id: sid, tag: tag, lang: lang, chars: chars, score: score, desc: desc };
}

function snippetCount(store) {
  return store.order.length;
}

function findIndex(store, sid) {
  for (let i = 0; i < store.order.length; i += 1) {
    if (store.order[i] === sid) {
      return i;
    }
  }
  return -1;
}

function getItem(store, sid) {
  if (Object.prototype.hasOwnProperty.call(store.items, sid)) {
    return store.items[sid];
  }
  return null;
}

function isFull(store) {
  return store.order.length >= MAX_SNIPPETS;
}

function putItem(store, item) {
  if (!Object.prototype.hasOwnProperty.call(store.items, item.id)) {
    store.order.push(item.id);
  }
  store.items[item.id] = item;
  store.seq += 1;
}

function dropItem(store, sid) {
  const idx = findIndex(store, sid);
  if (idx < 0) {
    return null;
  }
  const item = store.items[sid];
  delete store.items[sid];
  for (let i = idx; i < store.order.length - 1; i += 1) {
    store.order[i] = store.order[i + 1];
  }
  store.order.pop();
  return item;
}

function listItems(store, tag) {
  const out = [];
  for (const sid of store.order) {
    const item = store.items[sid];
    if (tag === "*" || item.tag === tag) {
      out.push(item);
    }
  }
  return out;
}

module.exports = {
  MAX_SNIPPETS,
  MAX_DESC_LEN,
  makeStore,
  makeItem,
  snippetCount,
  findIndex,
  getItem,
  isFull,
  putItem,
  dropItem,
  listItems,
};
