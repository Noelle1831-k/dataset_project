"use strict";

// State transitions: create, update and delete trip records.

const { validToken, parseBounded, parseActivityList, ID_MAX, DEST_MAX } = require("./parser");
const {
  MAX_DAY, MAX_BUDGET, MAX_SCORE, MAX_TRIPS,
  findIndex, countOf, addTrip, removeAt, getTrip,
} = require("./store");
const { histPush } = require("./history");

function validatePair(sBudget, sScore) {
  const budget = parseBounded(sBudget, 0, MAX_BUDGET);
  if (budget === null) {
    return { pair: null, err: "BUDGET" };
  }
  const score = parseBounded(sScore, 0, MAX_SCORE);
  if (score === null) {
    return { pair: null, err: "SCORE" };
  }
  return { pair: [budget, score], err: null };
}

function mutAdd(store, tid, dest, sStart, sEnd, sBudget, sScore, sActs) {
  if (!validToken(tid, ID_MAX)) {
    return "ID";
  }
  if (!validToken(dest, DEST_MAX)) {
    return "DEST";
  }
  const start = parseBounded(sStart, 0, MAX_DAY);
  const end = parseBounded(sEnd, 0, MAX_DAY);
  if (start === null || end === null) {
    return "RANGE";
  }
  if (start > end) {
    return "RANGE";
  }
  const checked = validatePair(sBudget, sScore);
  if (checked.err !== null) {
    return checked.err;
  }
  const acts = parseActivityList(sActs);
  if (acts === null) {
    return "ACT";
  }
  if (findIndex(store, tid) >= 0) {
    return "EXISTS";
  }
  if (countOf(store) >= MAX_TRIPS) {
    return "CAPACITY";
  }
  histPush(store, "ADD " + tid);
  addTrip(store, {
    id: tid,
    dest: dest,
    start: start,
    end: end,
    budget: checked.pair[0],
    score: checked.pair[1],
    acts: acts,
  });
  return null;
}

function mutUpd(store, tid, sBudget, sScore) {
  if (!validToken(tid, ID_MAX)) {
    return "ID";
  }
  const checked = validatePair(sBudget, sScore);
  if (checked.err !== null) {
    return checked.err;
  }
  const trip = getTrip(store, tid);
  if (trip === null) {
    return "MISSING";
  }
  histPush(store, "UPD " + tid);
  trip.budget = checked.pair[0];
  trip.score = checked.pair[1];
  return null;
}

function mutDel(store, tid) {
  if (!validToken(tid, ID_MAX)) {
    return "ID";
  }
  const idx = findIndex(store, tid);
  if (idx < 0) {
    return "MISSING";
  }
  histPush(store, "DEL " + tid);
  removeAt(store, idx);
  return null;
}

module.exports = { validatePair, mutAdd, mutUpd, mutDel };
