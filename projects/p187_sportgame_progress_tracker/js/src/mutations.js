"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");

function addEntry(tracker, tokens) {
  const sid = parser.parseBounded(tokens[1], parser.MIN_ID, parser.MAX_ID);
  const sport = parser.parseWord(tokens[2], "ERR SPORT", 12, false);
  const game = parser.parseWord(tokens[3], "ERR GAME", 12, true);
  const score = parser.parseBounded(tokens[4], parser.MIN_SCORE, parser.MAX_SCORE);
  const minutes = parser.parseBounded(tokens[5], parser.MIN_MINUTES, parser.MAX_MINUTES);
  const stat = parser.parseBounded(tokens[6], parser.MIN_STAT, parser.MAX_STAT);

  if (tracker.get(sid) !== undefined) {
    throw new parser.CommandError("ERR DUP");
  }
  if (tracker.isFull()) {
    throw new parser.CommandError("ERR FULL");
  }

  const entry = new store.Entry(sid, sport, game, score, minutes, stat,
    tracker.nextSeq());
  tracker.put(entry);
  store.pushHistory(tracker, { kind: "ADD", sid, old: null, snap: null });
  return "OK ADD " + sid + " " + ranking.compositeOf(entry);
}

function updateEntry(tracker, tokens) {
  const sid = parser.parseBounded(tokens[1], parser.MIN_ID, parser.MAX_ID);
  const score = parser.parseBounded(tokens[2], parser.MIN_SCORE, parser.MAX_SCORE);
  const minutes = parser.parseBounded(tokens[3], parser.MIN_MINUTES, parser.MAX_MINUTES);
  const stat = parser.parseBounded(tokens[4], parser.MIN_STAT, parser.MAX_STAT);

  const entry = tracker.get(sid);
  if (entry === undefined) {
    throw new parser.CommandError("ERR NOTFOUND");
  }

  const old = entry.copy();
  entry.score = score;
  entry.minutes = minutes;
  entry.stat = stat;
  store.pushHistory(tracker, { kind: "UPD", sid, old, snap: null });
  return "OK UPD " + sid + " " + ranking.compositeOf(entry);
}

function deleteEntry(tracker, tokens) {
  const sid = parser.parseBounded(tokens[1], parser.MIN_ID, parser.MAX_ID);
  const entry = tracker.get(sid);
  if (entry === undefined) {
    throw new parser.CommandError("ERR NOTFOUND");
  }
  tracker.drop(sid);
  store.pushHistory(tracker, { kind: "DEL", sid, old: entry.copy(), snap: null });
  return "OK DEL " + sid;
}

function resetAll(tracker) {
  const snap = tracker.snapshot();
  tracker.clear();
  store.pushHistory(tracker, { kind: "INIT", sid: 0, old: null, snap });
  return "OK INIT";
}

module.exports = { addEntry, updateEntry, deleteEntry, resetAll };
