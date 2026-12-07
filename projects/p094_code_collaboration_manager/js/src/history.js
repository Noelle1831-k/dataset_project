"use strict";

const st = require("./store");

const KIND_DEV = "DEV";
const KIND_FILE = "FILE";
const KIND_COMMIT = "COMMIT";

function record(store, kind, key, dev, prevLines, prevVersion, changed) {
  const rec = {
    kind: kind,
    key: key,
    dev: dev,
    prevLines: prevLines,
    prevVersion: prevVersion,
    changed: changed,
  };
  store.history.push(rec);
  while (store.history.length > st.MAX_HISTORY) {
    store.history.shift();
  }
}

function undo(store, tokens) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  if (store.history.length === 0) {
    return "ERR EMPTY";
  }
  const rec = store.history.pop();
  if (rec.kind === KIND_DEV) {
    store.devs.delete(rec.key);
    return "UNDO DEV " + rec.key;
  }
  if (rec.kind === KIND_FILE) {
    store.files.delete(rec.key);
    return "UNDO FILE " + rec.key;
  }
  const item = store.files.get(rec.key);
  if (item === undefined) {
    return "ERR EMPTY";
  }
  item.lines = rec.prevLines;
  item.version = rec.prevVersion;
  item.lock = rec.dev;
  item.patches = [];
  const dev = store.devs.get(rec.dev);
  if (dev !== undefined) {
    dev.commits = Math.max(0, dev.commits - 1);
    dev.linesChanged = Math.max(0, dev.linesChanged - rec.changed);
  }
  store.totalCommits = Math.max(0, store.totalCommits - 1);
  return "UNDO COMMIT " + item.fid;
}

module.exports = { KIND_DEV, KIND_FILE, KIND_COMMIT, record, undo };
