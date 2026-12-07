"use strict";

const store = require("./store");

const MAX_HISTORY = 64;

function record(hist, op, sid, before) {
  const entry = { op: op, id: sid, before: null };
  if (before !== null) {
    entry.before = {
      id: before.id,
      tag: before.tag,
      lang: before.lang,
      chars: before.chars,
      score: before.score,
      desc: before.desc,
    };
  }
  if (hist.length >= MAX_HISTORY) {
    for (let i = 1; i < hist.length; i += 1) {
      hist[i - 1] = hist[i];
    }
    hist.pop();
  }
  hist.push(entry);
}

function depth(hist) {
  return hist.length;
}

function opUndo(st, hist) {
  if (hist.length === 0) {
    return ["ERR NOHIST"];
  }
  const entry = hist.pop();
  const op = entry.op;
  if (op === "ADD") {
    store.dropItem(st, entry.id);
    return ["OK UNDO ADD " + String(store.snippetCount(st))];
  }
  const item = entry.before;
  if (item === null) {
    return ["ERR NOHIST"];
  }
  store.putItem(st, item);
  if (op === "DEL") {
    return ["OK UNDO DEL " + item.id + " " + String(store.snippetCount(st))];
  }
  return ["OK UNDO " + op + " " + item.id];
}

module.exports = { MAX_HISTORY, record, depth, opUndo };
