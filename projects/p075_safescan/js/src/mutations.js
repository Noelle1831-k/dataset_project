"use strict";

// Create, scan, verify, delete and configure transitions with invariant checks.

const { parseBounded, normalizeKind, normalizeHash } = require("./parser");
const { cloneItem } = require("./store");
const { push: pushUndo } = require("./history");

const SIZE_MAX = 1000000000;
const KIND_BONUS = { FILE: 0, APP: 5, SYS: 10 };

function threatScore(item) {
  let acc = 0;
  for (const ch of item.hash) {
    acc = (acc * 31 + ch.charCodeAt(0)) % 10000;
  }
  let sizePenalty = Math.floor(item.size / 1024);
  if (sizePenalty > 30) {
    sizePenalty = 30;
  }
  const entropy = acc % 21;
  const probe = acc % 7;
  let total = item.severity + KIND_BONUS[item.kind];
  total += sizePenalty + entropy + probe * 2;
  if (total > 100) {
    total = 100;
  }
  if (total < 0) {
    total = 0;
  }
  return total;
}

function findingsFor(item, score) {
  let base = Math.floor(score / 20);
  if (Math.floor(item.size / 1024) >= 8) {
    base += 1;
  }
  return base + item.tampered;
}

function cmdAdd(tokens, store) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const idCheck = parseBounded(tokens[0], 1, 9999);
  if (idCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (idCheck.status === "range") {
    return "ERR ARG";
  }
  const kind = normalizeKind(tokens[1]);
  if (!kind) {
    return "ERR KIND";
  }
  const sizeCheck = parseBounded(tokens[2], 0, SIZE_MAX);
  if (sizeCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (sizeCheck.status === "range") {
    return "ERR RANGE";
  }
  const digest = normalizeHash(tokens[3]);
  if (!digest) {
    return "ERR ARG";
  }
  const sevCheck = parseBounded(tokens[4], 0, 100);
  if (sevCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (sevCheck.status === "range") {
    return "ERR RANGE";
  }
  if (store.get(idCheck.value) !== null) {
    return "ERR DUP_ID";
  }
  const item = store.newItem(idCheck.value, kind, sizeCheck.value, digest, sevCheck.value);
  pushUndo(store, "ADD", null, item.id);
  store.put(item);
  return "OK ADD " + item.id;
}

function cmdScan(tokens, store) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  const idCheck = parseBounded(tokens[0], 1, 9999);
  if (idCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (idCheck.status === "range") {
    return "ERR ARG";
  }
  const item = store.get(idCheck.value);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  pushUndo(store, "SCAN", cloneItem(item));
  const score = threatScore(item);
  item.score = score;
  item.status = "SCANNED";
  item.findings = findingsFor(item, score);
  let verdict = "CLEAR";
  if (score >= store.threshold || item.tampered) {
    item.alerts += 1;
    store.alerts += 1;
    verdict = "ALERT";
  }
  return "SCAN " + item.id + " SCORE " + score + " FINDINGS " + item.findings + " " + verdict;
}

function cmdIntegrity(tokens, store) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const idCheck = parseBounded(tokens[0], 1, 9999);
  if (idCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (idCheck.status === "range") {
    return "ERR ARG";
  }
  const digest = normalizeHash(tokens[1]);
  if (!digest) {
    return "ERR ARG";
  }
  const item = store.get(idCheck.value);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  pushUndo(store, "INTEGRITY", cloneItem(item));
  if (digest === item.hash) {
    item.tampered = 0;
    return "INTEGRITY " + item.id + " MATCH";
  }
  item.tampered = 1;
  item.alerts += 1;
  store.alerts += 1;
  return "INTEGRITY " + item.id + " MISMATCH ALERT";
}

function cmdDel(tokens, store) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  const idCheck = parseBounded(tokens[0], 1, 9999);
  if (idCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (idCheck.status === "range") {
    return "ERR ARG";
  }
  const item = store.get(idCheck.value);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  pushUndo(store, "DEL", cloneItem(item));
  store.remove(item.id);
  return "OK DEL " + item.id;
}

function cmdSet(tokens, store) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  const valueCheck = parseBounded(tokens[0], 0, 100);
  if (valueCheck.status === "syntax") {
    return "ERR SYNTAX";
  }
  if (valueCheck.status === "range") {
    return "ERR RANGE";
  }
  pushUndo(store, "SET", null);
  store.threshold = valueCheck.value;
  return "OK SET " + valueCheck.value;
}

module.exports = { threatScore, findingsFor, cmdAdd, cmdScan, cmdIntegrity, cmdDel, cmdSet };
