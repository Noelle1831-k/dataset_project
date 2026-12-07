"use strict";

const { arity, parseCategory, parseHex, parseNote, parseUint, validName } = require("./parser");
const { makeColor } = require("./store");

const PID_MIN = 1;
const PID_MAX = 999999;

function create(store, toks) {
  if (!arity(toks, 3, 3)) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  if (pid === null) {
    return { ok: false, line: "ERR ARGS" };
  }
  if (!validName(toks[2])) {
    return { ok: false, line: "ERR ARGS" };
  }
  const cat = parseCategory(toks[3]);
  if (cat === null) {
    return { ok: false, line: "ERR CAT" };
  }
  if (store.exists(pid)) {
    return { ok: false, line: "ERR EXISTS" };
  }
  store.create(pid, toks[2], cat);
  return { ok: true, line: "OK PALETTE " + pid };
}

function add(store, toks) {
  if (!arity(toks, 3, 3)) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  if (pid === null) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pal = store.get(pid);
  if (pal === undefined) {
    return { ok: false, line: "ERR NOENT" };
  }
  if (parseHex(toks[2]) === null) {
    return { ok: false, line: "ERR HEX" };
  }
  const note = parseNote(toks[3]);
  if (note === null) {
    return { ok: false, line: "ERR NOTE" };
  }
  const color = makeColor(toks[2], note);
  pal.colors.push(color);
  return { ok: true, line: "OK ADD " + pid + " " + (pal.colors.length - 1) };
}

function remove(store, toks) {
  if (!arity(toks, 2, 2)) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  const index = parseUint(toks[2], 0, PID_MAX);
  if (pid === null || index === null) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pal = store.get(pid);
  if (pal === undefined) {
    return { ok: false, line: "ERR NOENT" };
  }
  if (index >= pal.colors.length) {
    return { ok: false, line: "ERR RANGE" };
  }
  pal.colors.splice(index, 1);
  return { ok: true, line: "OK DEL " + pid + " " + index };
}

function move(store, toks) {
  if (!arity(toks, 3, 3)) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  const src = parseUint(toks[2], 0, PID_MAX);
  const dst = parseUint(toks[3], 0, PID_MAX);
  if (pid === null || src === null || dst === null) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pal = store.get(pid);
  if (pal === undefined) {
    return { ok: false, line: "ERR NOENT" };
  }
  const size = pal.colors.length;
  if (src >= size || dst >= size) {
    return { ok: false, line: "ERR RANGE" };
  }
  const color = pal.colors.splice(src, 1)[0];
  pal.colors.splice(dst, 0, color);
  return { ok: true, line: "OK MOVE " + pid + " " + dst };
}

function duplicate(store, toks) {
  if (!arity(toks, 2, 2)) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  const index = parseUint(toks[2], 0, PID_MAX);
  if (pid === null || index === null) {
    return { ok: false, line: "ERR ARGS" };
  }
  const pal = store.get(pid);
  if (pal === undefined) {
    return { ok: false, line: "ERR NOENT" };
  }
  if (index >= pal.colors.length) {
    return { ok: false, line: "ERR RANGE" };
  }
  const source = pal.colors[index];
  const clone = Object.assign({}, source);
  pal.colors.splice(index + 1, 0, clone);
  return { ok: true, line: "OK DUP " + pid + " " + (index + 1) };
}

function dispatch(store, cmd, toks) {
  if (cmd === "PALETTE") {
    return create(store, toks);
  }
  if (cmd === "ADD") {
    return add(store, toks);
  }
  if (cmd === "DEL") {
    return remove(store, toks);
  }
  if (cmd === "MOVE") {
    return move(store, toks);
  }
  if (cmd === "DUP") {
    return duplicate(store, toks);
  }
  return { ok: false, line: "ERR CMD" };
}

module.exports = { create, add, remove, move, duplicate, dispatch };
