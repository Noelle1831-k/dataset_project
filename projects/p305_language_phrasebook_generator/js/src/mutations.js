"use strict";

const {
  isIdent,
  isText,
  parseCategory,
  parseField,
  parseInteger,
  parseLevel,
  parseMastery,
} = require("./parser");
const { makeRecord } = require("./store");

const QUIZ_LIMIT = 50;
const MASTERY_MAX = 100;
const MASTERY_MIN = 0;

function doAdd(store, journal, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  if (!isIdent(pid)) {
    return ["ERR ID"];
  }
  const cat = parseCategory(args[1]);
  if (cat === null) {
    return ["ERR CAT"];
  }
  const level = parseLevel(args[2]);
  if (level === null) {
    return ["ERR LEVEL"];
  }
  if (!isText(args[3])) {
    return ["ERR TEXT"];
  }
  if (store.has(pid)) {
    return ["ERR DUP"];
  }
  if (store.full()) {
    return ["ERR FULL"];
  }
  journal.push(pid, "ADD", null);
  store.put(pid, makeRecord(pid, cat, level, args[3], 0));
  return ["OK ADD " + pid];
}

function doUpd(store, journal, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  if (!isIdent(pid)) {
    return ["ERR ID"];
  }
  const field = parseField(args[1]);
  if (field === null) {
    return ["ERR FIELD"];
  }
  const rec = store.get(pid);
  if (rec === undefined) {
    return ["ERR NOENT"];
  }
  const value = args[2];
  let cat = null;
  let level = 0;
  let mastery = 0;
  if (field === "cat") {
    cat = parseCategory(value);
    if (cat === null) {
      return ["ERR CAT"];
    }
  } else if (field === "level") {
    level = parseLevel(value);
    if (level === null) {
      return ["ERR LEVEL"];
    }
  } else if (field === "mastery") {
    mastery = parseMastery(value);
    if (mastery === null) {
      return ["ERR VALUE"];
    }
  } else if (!isText(value)) {
    return ["ERR TEXT"];
  }
  journal.push(pid, "UPD", rec.image());
  if (field === "cat") {
    rec.cat = cat;
  } else if (field === "level") {
    rec.level = level;
  } else if (field === "mastery") {
    rec.mastery = mastery;
  } else {
    rec.text = value;
  }
  return ["OK UPD " + pid];
}

function doDel(store, journal, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  if (!isIdent(pid)) {
    return ["ERR ID"];
  }
  if (!store.has(pid)) {
    return ["ERR NOENT"];
  }
  const rec = store.get(pid);
  journal.push(pid, "DEL", rec.image());
  store.drop(pid);
  return ["OK DEL " + pid];
}

function doQuiz(store, journal, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  if (!isIdent(pid)) {
    return ["ERR ID"];
  }
  const delta = parseInteger(args[1]);
  if (delta === null) {
    return ["ERR ARG"];
  }
  if (delta < -QUIZ_LIMIT || delta > QUIZ_LIMIT) {
    return ["ERR ARG"];
  }
  const rec = store.get(pid);
  if (rec === undefined) {
    return ["ERR NOENT"];
  }
  journal.push(pid, "QUIZ", rec.image());
  store.attempts += 1;
  let next = rec.mastery + delta;
  if (next > MASTERY_MAX) {
    next = MASTERY_MAX;
  }
  if (next < MASTERY_MIN) {
    next = MASTERY_MIN;
  }
  rec.mastery = next;
  return ["OK QUIZ " + pid + " " + next];
}

module.exports = { doAdd, doUpd, doDel, doQuiz, QUIZ_LIMIT, MASTERY_MAX, MASTERY_MIN };
