"use strict";

const history = require("./history");
const parser = require("./parser");
const entities = require("./store");

const LIMITS = [
  [0, 99],
  [0, 99],
  [0, 999],
  [0, 99],
];

function readMetrics(parts) {
  const numbers = [];
  for (let idx = 0; idx < 4; idx += 1) {
    const value = parser.parseInteger(parts[idx]);
    if (value === null) {
      return { code: "ERR BAD_ARG", values: null };
    }
    const low = LIMITS[idx][0];
    const high = LIMITS[idx][1];
    if (value < low || value > high) {
      return { code: "ERR RANGE", values: null };
    }
    numbers.push(value);
  }
  if (numbers[0] > numbers[3]) {
    return { code: "ERR RANGE", values: null };
  }
  return { code: "", values: [numbers[0], numbers[1], numbers[2], numbers[3]] };
}

function addAthlete(store, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG_COUNT";
  }
  const athId = tokens[1];
  const name = tokens[2];
  if (!parser.isWord(athId, parser.MAX_WORD) || !parser.isWord(name, parser.MAX_WORD)) {
    return "ERR BAD_ARG";
  }
  if (store.findAthlete(athId) !== null) {
    return "ERR DUP_ID";
  }
  if (store.rosterSize() >= store.capacity) {
    return "ERR CAPACITY";
  }
  const athlete = new entities.Athlete(athId, name, store.sport);
  store.athletes[athId] = athlete;
  history.push(store, { kind: "ADD", athId: athId });
  return "OK ADD " + athId + " " + name + " " + store.sport;
}

function addRecord(store, tokens) {
  if (tokens.length !== 7) {
    return "ERR ARG_COUNT";
  }
  const rid = parser.parseId(tokens[1]);
  if (rid === null) {
    return "ERR BAD_ARG";
  }
  const athId = tokens[2];
  if (!parser.isWord(athId, parser.MAX_WORD)) {
    return "ERR BAD_ARG";
  }
  const parsed = readMetrics(tokens.slice(3, 7));
  if (parsed.values === null) {
    return parsed.code;
  }
  if (store.findRecord(rid) !== null) {
    return "ERR DUP_RID";
  }
  if (store.findAthlete(athId) === null) {
    return "ERR NO_ATHLETE";
  }
  if (store.recordSize() >= store.capacity) {
    return "ERR CAPACITY";
  }
  const values = parsed.values;
  const rec = new entities.PerformanceRecord(rid, athId, values[0], values[1], values[2], values[3]);
  store.attachRecord(rec);
  history.push(store, { kind: "RECORD", rid: rid });
  return "OK RECORD " + rid;
}

function editRecord(store, tokens) {
  if (tokens.length !== 6) {
    return "ERR ARG_COUNT";
  }
  const rid = parser.parseId(tokens[1]);
  if (rid === null) {
    return "ERR BAD_ARG";
  }
  const parsed = readMetrics(tokens.slice(2, 6));
  if (parsed.values === null) {
    return parsed.code;
  }
  const rec = store.findRecord(rid);
  if (rec === null) {
    return "ERR NO_RECORD";
  }
  const prev = rec.metrics();
  rec.assign(parsed.values[0], parsed.values[1], parsed.values[2], parsed.values[3]);
  history.push(store, { kind: "EDIT", rid: rid, prev: prev });
  return "OK EDIT " + rid;
}

function deleteRecord(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARG_COUNT";
  }
  const rid = parser.parseId(tokens[1]);
  if (rid === null) {
    return "ERR BAD_ARG";
  }
  const rec = store.findRecord(rid);
  if (rec === null) {
    return "ERR NO_RECORD";
  }
  const snapshot = new entities.PerformanceRecord(rid, rec.athId, rec.goals, rec.assists, rec.minutes, rec.shots);
  store.detachRecord(rid);
  history.push(store, { kind: "DEL", rid: rid, snap: snapshot });
  return "OK DEL " + rid;
}

function initSession(store, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG_COUNT";
  }
  const sport = tokens[1];
  const capacity = parser.parseInteger(tokens[2]);
  if (!parser.isWord(sport, parser.MAX_SPORT)) {
    return "ERR BAD_ARG";
  }
  if (capacity === null || capacity < 1 || capacity > 50000) {
    return "ERR RANGE";
  }
  store.reset(sport, capacity);
  return "OK INIT " + sport + " " + capacity;
}

module.exports = { readMetrics, addAthlete, addRecord, editRecord, deleteRecord, initSession };
