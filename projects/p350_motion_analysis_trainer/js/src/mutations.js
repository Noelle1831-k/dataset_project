"use strict";

const { MAX_RECORDS, validAthlete } = require("./parser");
const { Record } = require("./store");

function addRecord(store, history, rid, athlete, sport, score, frames) {
  if (!validAthlete(athlete)) {
    return "ERR ARGS";
  }
  if (store.contains(rid)) {
    return "ERR DUP_ID";
  }
  if (store.size() >= MAX_RECORDS) {
    return "ERR STATE";
  }
  const rec = new Record(rid, athlete, sport, score, frames);
  if (!store.insert(rec)) {
    return "ERR STATE";
  }
  history.pushDelete(rid);
  return "OK ADD " + rid;
}

function updateRecord(store, history, rid, score, frames) {
  const rec = store.get(rid);
  if (rec === null) {
    return "ERR NOT_FOUND";
  }
  const previousScore = rec.score;
  const previousFrames = rec.frames;
  history.pushUpdate(rid, previousScore, previousFrames);
  rec.score = score;
  rec.frames = frames;
  return "OK UPDATE " + rid;
}

function deleteRecord(store, history, rid) {
  const rec = store.get(rid);
  if (rec === null) {
    return "ERR NOT_FOUND";
  }
  history.pushAdd(rec.clone());
  store.remove(rid);
  return "OK DEL " + rid;
}

module.exports = { addRecord, updateRecord, deleteRecord };
