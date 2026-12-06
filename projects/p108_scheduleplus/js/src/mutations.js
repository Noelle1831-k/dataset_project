"use strict";

const parser = require("./parser");

function doAdd(store, hist, args) {
  if (args.length !== 5) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.checkId(tid) || !parser.checkTitle(args[1])) {
    return ["ERR ARG"];
  }
  const prio = parser.parse_int(args[2]);
  const start = parser.parse_int(args[3]);
  const dur = parser.parse_int(args[4]);
  if (prio === null || start === null || dur === null) {
    return ["ERR PARSE"];
  }
  if (!parser.checkPriority(prio) || !parser.checkSlot(start, dur)) {
    return ["ERR RANGE"];
  }
  if (store.has(tid)) {
    return ["ERR DUP"];
  }
  const task = { id: tid, title: args[1], priority: prio, start: start, duration: dur };
  store.put(task);
  hist.push("ADD", task);
  return ["OK ADD " + tid];
}

function doUpdate(store, hist, args) {
  if (args.length !== 4) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.checkId(tid)) {
    return ["ERR ARG"];
  }
  const prio = parser.parse_int(args[1]);
  const start = parser.parse_int(args[2]);
  const dur = parser.parse_int(args[3]);
  if (prio === null || start === null || dur === null) {
    return ["ERR PARSE"];
  }
  if (!parser.checkPriority(prio) || !parser.checkSlot(start, dur)) {
    return ["ERR RANGE"];
  }
  const old = store.get(tid);
  if (old === undefined) {
    return ["ERR NOENT"];
  }
  hist.push("UPDATE", old);
  const fresh = { id: tid, title: old.title, priority: prio, start: start, duration: dur };
  store.put(fresh);
  return ["OK UPDATE " + tid];
}

function doDelete(store, hist, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const tid = args[0];
  if (!parser.checkId(tid)) {
    return ["ERR ARG"];
  }
  const task = store.get(tid);
  if (task === undefined) {
    return ["ERR NOENT"];
  }
  hist.push("DEL", task);
  store.remove(tid);
  return ["OK DEL " + tid];
}

function doUndo(store, hist) {
  const record = hist.pop();
  if (record === null) {
    return ["ERR STATE"];
  }
  const saved = record.task;
  if (record.op === "ADD") {
    store.remove(saved.id);
  } else {
    store.put(store.cloneTask(saved));
  }
  return ["OK UNDO " + saved.id + " " + record.op];
}

module.exports = { doAdd, doUpdate, doDelete, doUndo };
