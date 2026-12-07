"use strict";

const { ParseError, parseIntStrict, parseMode, parseName } = require("./parser");
const { MAX_ROUTES } = require("./store");

const START_MIN = 0;
const END_MAX = 1440;
const DIST_MIN = 1;
const COST_MIN = 0;

function buildLeg(rid, name, mode, start, end, dist, cost) {
  if (end <= start) {
    throw new ParseError("ARG");
  }
  return {
    id: rid, name: name, mode: mode, start: start, end: end,
    dist: dist, cost: cost, seq: null
  };
}

function fieldValue(field, token) {
  if (field === "name") {
    return parseName(token);
  }
  if (field === "mode") {
    return parseMode(token);
  }
  if (field === "start") {
    return parseIntStrict(token, START_MIN, END_MAX);
  }
  if (field === "end") {
    return parseIntStrict(token, START_MIN, END_MAX);
  }
  if (field === "dist") {
    return parseIntStrict(token, DIST_MIN, 100000);
  }
  return parseIntStrict(token, COST_MIN, 1000000);
}

function addLeg(store, rid, name, mode, start, end, dist, cost) {
  if (store.has(rid)) {
    throw new ParseError("DUP");
  }
  if (store.count() >= MAX_ROUTES) {
    throw new ParseError("CAP");
  }
  const leg = buildLeg(rid, name, mode, start, end, dist, cost);
  store.insert(leg);
  store.record({ kind: "add", id: rid });
  return ["OK ADDED " + rid + " " + store.count()];
}

function updateLeg(store, rid, field, token) {
  const leg = store.need(rid);
  const value = fieldValue(field, token);
  const probe = Object.assign({}, leg);
  probe[field] = value;
  if (probe.end <= probe.start) {
    throw new ParseError("ARG");
  }
  const old = leg[field];
  leg[field] = value;
  store.record({ kind: "update", id: rid, field: field, old: old });
  return ["OK UPDATED " + rid + " " + field + " " + store.count()];
}

function deleteLeg(store, rid) {
  const leg = store.need(rid);
  store.remove(rid);
  store.record({ kind: "del", id: rid, leg: Object.assign({}, leg) });
  return ["OK DELETED " + rid + " " + store.count()];
}

module.exports = { buildLeg, addLeg, updateLeg, deleteLeg, fieldValue };
