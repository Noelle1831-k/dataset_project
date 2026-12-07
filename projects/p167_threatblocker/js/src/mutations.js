"use strict";

const { Rule, CAPACITY } = require("./store");
const { parsePositive, parseName, parseUint, inRange } = require("./parser");

function addRule(store, args) {
  if (args.length !== 5) {
    return "ERR ARGS";
  }
  const rid = parsePositive(args[0]);
  if (rid === null) {
    return "ERR BAD_ID";
  }
  const name = parseName(args[1]);
  if (name === null) {
    return "ERR BAD_NAME";
  }
  const sev = inRange(args[2], 1, 100);
  if (sev === null) {
    return "ERR BAD_SEV";
  }
  const cat = inRange(args[3], 1, 5);
  if (cat === null) {
    return "ERR BAD_CAT";
  }
  const hits = parseUint(args[4]);
  if (hits === null) {
    return "ERR BAD_HITS";
  }
  if (store.get(rid) !== undefined) {
    return "ERR DUP_ID";
  }
  if (store.size() >= CAPACITY) {
    return "ERR FULL";
  }
  store.snapshot();
  store.rules.set(rid, new Rule(rid, name, sev, cat, hits));
  return "OK ADD " + rid;
}

function updateRule(store, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const rid = parsePositive(args[0]);
  if (rid === null) {
    return "ERR BAD_ID";
  }
  const sev = inRange(args[1], 1, 100);
  if (sev === null) {
    return "ERR BAD_SEV";
  }
  const cat = inRange(args[2], 1, 5);
  if (cat === null) {
    return "ERR BAD_CAT";
  }
  const hits = parseUint(args[3]);
  if (hits === null) {
    return "ERR BAD_HITS";
  }
  const rule = store.get(rid);
  if (rule === undefined) {
    return "ERR NO_ID";
  }
  store.snapshot();
  rule.sev = sev;
  rule.cat = cat;
  rule.hits = hits;
  return "OK UPD " + rid;
}

function deleteRule(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const rid = parsePositive(args[0]);
  if (rid === null) {
    return "ERR BAD_ID";
  }
  if (store.get(rid) === undefined) {
    return "ERR NO_ID";
  }
  store.snapshot();
  store.rules.delete(rid);
  return "OK DEL " + rid;
}

function toggleRule(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const rid = parsePositive(args[0]);
  if (rid === null) {
    return "ERR BAD_ID";
  }
  const flag = inRange(args[1], 0, 1);
  if (flag === null) {
    return "ERR BAD_FLAG";
  }
  const rule = store.get(rid);
  if (rule === undefined) {
    return "ERR NO_ID";
  }
  store.snapshot();
  rule.en = flag;
  return "OK TOG " + rid + " " + flag;
}

module.exports = { addRule, updateRule, deleteRule, toggleRule };
