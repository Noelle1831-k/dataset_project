"use strict";

const { Snippet } = require("./store");

function record(history, store, action) {
  history.record(store, action);
}

function addItem(store, history, sid, lang, size, score, tags) {
  if (store.find(sid) !== undefined) {
    return ["ERR EXISTS"];
  }
  record(history, store, "ADD");
  store.insert(new Snippet(sid, lang, size, score, 0, tags));
  return ["OK ADD " + sid + " " + store.count()];
}

function modifyItem(store, history, sid, size, score, tags) {
  const item = store.find(sid);
  if (item === undefined) {
    return ["ERR NOT_FOUND"];
  }
  record(history, store, "MOD");
  item.size = size;
  item.score = score;
  item.tags = tags;
  return ["OK MOD " + sid];
}

function useItem(store, history, sid) {
  const item = store.find(sid);
  if (item === undefined) {
    return ["ERR NOT_FOUND"];
  }
  record(history, store, "USE");
  item.uses += 1;
  return ["OK USE " + sid + " " + item.uses];
}

function dropItem(store, history, sid) {
  if (store.find(sid) === undefined) {
    return ["ERR NOT_FOUND"];
  }
  record(history, store, "DROP");
  store.remove(sid);
  return ["OK DROP " + sid + " " + store.count()];
}

module.exports = { addItem, modifyItem, useItem, dropItem };
