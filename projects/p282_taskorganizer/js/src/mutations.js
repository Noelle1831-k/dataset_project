"use strict";

const { isValidId, isValidTag, parseInteger, parseIntIn } = require("./parser");
const { newTask } = require("./store");

const FIELDS = ["prio", "dur", "start", "deadline", "tag"];

function validateSlot(prio, dur, start, deadline) {
  if (prio < 1 || prio > 5) {
    return false;
  }
  if (dur < 1 || dur > 480) {
    return false;
  }
  if (start < 0 || start > 100000) {
    return false;
  }
  if (deadline <= start || deadline > 200000) {
    return false;
  }
  return true;
}

function handleAdd(store, journal, args) {
  if (args.length !== 6) {
    return [false, "ERR ARG"];
  }
  const id = args[0];
  if (!isValidId(id)) {
    return [false, "ERR SYNTAX"];
  }
  const prio = parseInteger(args[1]);
  const dur = parseInteger(args[2]);
  const start = parseInteger(args[3]);
  const deadline = parseInteger(args[4]);
  if (!prio.ok || !dur.ok || !start.ok || !deadline.ok) {
    return [false, "ERR SYNTAX"];
  }
  if (!isValidTag(args[5])) {
    return [false, "ERR SYNTAX"];
  }
  if (!validateSlot(prio.value, dur.value, start.value, deadline.value)) {
    return [false, "ERR RANGE"];
  }
  if (store.find(id) !== undefined) {
    return [false, "ERR DUP"];
  }
  if (store.isFull()) {
    return [false, "ERR CAP"];
  }
  store.insert(newTask(id, prio.value, dur.value, start.value, deadline.value, args[5]));
  journal.push(id, false, null);
  return [true, "OK ADD " + id];
}

function parseFieldValue(field, token) {
  if (field === "tag") {
    return { ok: isValidTag(token), value: token };
  }
  if (field === "prio") {
    return parseIntIn(token, 1, 5);
  }
  if (field === "dur") {
    return parseIntIn(token, 1, 480);
  }
  if (field === "start") {
    return parseIntIn(token, 0, 100000);
  }
  return parseIntIn(token, 1, 200000);
}

function handleUpdate(store, journal, args) {
  if (args.length !== 3) {
    return [false, "ERR ARG"];
  }
  const id = args[0];
  if (!isValidId(id)) {
    return [false, "ERR SYNTAX"];
  }
  const task = store.find(id);
  if (task === undefined) {
    return [false, "ERR NOTFOUND"];
  }
  const field = args[1];
  if (FIELDS.indexOf(field) < 0) {
    return [false, "ERR FIELD"];
  }
  const parsed = parseFieldValue(field, args[2]);
  if (!parsed.ok) {
    if (field === "tag") {
      return [false, "ERR SYNTAX"];
    }
    return [false, "ERR RANGE"];
  }
  let start = task.start;
  let deadline = task.deadline;
  if (field === "start") {
    start = parsed.value;
  }
  if (field === "deadline") {
    deadline = parsed.value;
  }
  if (deadline <= start) {
    return [false, "ERR RANGE"];
  }
  journal.push(id, true, Object.assign({}, task));
  const updated = Object.assign({}, task);
  updated[field] = parsed.value;
  store.replace(id, updated);
  return [true, "OK UPD " + id];
}

function handleProgress(store, journal, args) {
  if (args.length !== 2) {
    return [false, "ERR ARG"];
  }
  const id = args[0];
  if (!isValidId(id)) {
    return [false, "ERR SYNTAX"];
  }
  const task = store.find(id);
  if (task === undefined) {
    return [false, "ERR NOTFOUND"];
  }
  const delta = parseIntIn(args[1], -100, 100);
  if (!delta.ok) {
    return [false, "ERR SYNTAX"];
  }
  journal.push(id, true, Object.assign({}, task));
  let total = task.progress + delta.value;
  if (total < 0) {
    total = 0;
  }
  if (total > 100) {
    total = 100;
  }
  const updated = Object.assign({}, task);
  updated.progress = total;
  store.replace(id, updated);
  return [true, "OK PROG " + id + " " + total];
}

function handleDelete(store, journal, args) {
  if (args.length !== 1) {
    return [false, "ERR ARG"];
  }
  const id = args[0];
  if (!isValidId(id)) {
    return [false, "ERR SYNTAX"];
  }
  const task = store.remove(id);
  if (task === null) {
    return [false, "ERR NOTFOUND"];
  }
  journal.push(id, true, task);
  return [true, "OK DEL " + id];
}

module.exports = { FIELDS, validateSlot, handleAdd, handleUpdate, handleProgress, handleDelete };
