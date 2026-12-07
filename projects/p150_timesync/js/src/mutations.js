"use strict";

// State transitions for add, update and delete with invariant checks.

const parser = require("./parser");
const store = require("./store");

const ERR_ARGS = "ERR ARGS";
const ERR_ID = "ERR ID";
const ERR_RANGE = "ERR RANGE";
const ERR_TITLE = "ERR TITLE";
const ERR_LIMIT = "ERR LIMIT";

function checkSlot(prio, start, dur) {
  if (prio < 0 || prio > 5) {
    return ERR_RANGE;
  }
  if (start < 0 || start > store.DAY_MIN - store.SLOT_MIN) {
    return ERR_RANGE;
  }
  if (dur < store.SLOT_MIN || dur > 480) {
    return ERR_RANGE;
  }
  if (dur % store.SLOT_MIN !== 0) {
    return ERR_RANGE;
  }
  if (start + dur > store.DAY_MIN) {
    return ERR_RANGE;
  }
  return null;
}

function numericTriple(parts) {
  const prio = parser.parseIntStrict(parts[0]);
  const start = parser.parseIntStrict(parts[1]);
  const dur = parser.parseIntStrict(parts[2]);
  if (prio === null || start === null || dur === null) {
    return null;
  }
  return [prio, start, dur];
}

function doAdd(st, hist, parts) {
  if (!parser.needArgs(parts, 5)) {
    return ERR_ARGS;
  }
  const tid = parser.parseUint(parts[0]);
  if (tid === null || st.exists(tid)) {
    return ERR_ID;
  }
  const triple = numericTriple(parts.slice(1, 4));
  if (triple === null) {
    return ERR_ARGS;
  }
  const [prio, start, dur] = triple;
  const err = checkSlot(prio, start, dur);
  if (err !== null) {
    return err;
  }
  const title = parser.joinTitle(parts, 4);
  if (!parser.validTitle(title)) {
    return ERR_TITLE;
  }
  if (st.count() >= store.MAX_TASKS) {
    return ERR_LIMIT;
  }
  st.insert(new store.Task(tid, title, prio, start, dur));
  hist.recordAdd(tid);
  return "OK ADD " + tid;
}

function doUpd(st, hist, parts) {
  if (!parser.needArgs(parts, 4)) {
    return ERR_ARGS;
  }
  const tid = parser.parseUint(parts[0]);
  if (tid === null) {
    return ERR_ID;
  }
  const task = st.get(tid);
  if (task === null) {
    return ERR_ID;
  }
  const triple = numericTriple(parts.slice(1, 4));
  if (triple === null) {
    return ERR_ARGS;
  }
  const [prio, start, dur] = triple;
  const err = checkSlot(prio, start, dur);
  if (err !== null) {
    return err;
  }
  hist.recordUpdate(task.clone());
  task.prio = prio;
  task.start = start;
  task.dur = dur;
  return "OK UPD " + tid;
}

function doDel(st, hist, parts) {
  if (!parser.needArgs(parts, 1)) {
    return ERR_ARGS;
  }
  const tid = parser.parseUint(parts[0]);
  if (tid === null) {
    return ERR_ID;
  }
  const task = st.get(tid);
  if (task === null) {
    return ERR_ID;
  }
  hist.recordDelete(task.clone());
  st.remove(tid);
  return "OK DEL " + tid;
}

function doUndo(st, hist, parts) {
  if (parts.length > 0) {
    return ERR_ARGS;
  }
  if (!hist.canUndo()) {
    return "ERR EMPTY";
  }
  hist.undo(st);
  return "OK UNDO " + hist.undoCount;
}

module.exports = { checkSlot, doAdd, doUpd, doDel, doUndo };
