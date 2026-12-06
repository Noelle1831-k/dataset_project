"use strict";

const { MAX_SKILLS, Skill, progressOf, statusIndex } = require("./store");
const parser = require("./parser");
const history = require("./history");

function doAdd(store, tokens) {
  if (tokens.length !== 6) {
    return "ERR ARGS";
  }
  const sid = tokens[1];
  const name = tokens[2];
  const category = tokens[3];
  if (!parser.isIdent(sid, parser.MAX_ID_LEN)) {
    return "ERR ARGS";
  }
  if (!parser.isIdent(name, parser.MAX_NAME_LEN)) {
    return "ERR ARGS";
  }
  if (!parser.isIdent(category, parser.MAX_CATEGORY_LEN)) {
    return "ERR ARGS";
  }
  const difficulty = parser.parseInteger(tokens[4]);
  const target = parser.parseInteger(tokens[5]);
  if (difficulty === null || target === null) {
    return "ERR ARGS";
  }
  if (difficulty < 1 || difficulty > 10) {
    return "ERR RANGE";
  }
  if (target < 1 || target > 1000000) {
    return "ERR RANGE";
  }
  if (store.get(sid) !== null) {
    return "ERR DUP_ID";
  }
  if (store.count() >= MAX_SKILLS) {
    return "ERR FULL";
  }
  const skill = new Skill(sid, name, category, difficulty, target);
  store.add(skill);
  history.record(store, false, skill.clone());
  return "OK ADD " + sid;
}

function doLog(store, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const reps = parser.parseInteger(tokens[2]);
  const points = parser.parseInteger(tokens[3]);
  if (reps === null || points === null) {
    return "ERR ARGS";
  }
  if (reps < 1 || reps > 1000 || points < 0 || points > 1000) {
    return "ERR RANGE";
  }
  const skill = store.get(tokens[1]);
  if (skill === null) {
    return "ERR NO_ID";
  }
  history.record(store, true, skill.clone());
  skill.totalReps += reps;
  skill.totalPoints += points;
  if (points > skill.best) {
    skill.best = points;
  }
  skill.logCount += 1;
  return "OK LOG " + skill.sid + " " + progressOf(skill);
}

function doSet(store, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const skill = store.get(tokens[1]);
  if (skill === null) {
    return "ERR NO_ID";
  }
  const field = tokens[2];
  const raw = tokens[3];
  if (field === "difficulty") {
    const value = parser.parseInteger(raw);
    if (value === null) {
      return "ERR ARGS";
    }
    if (value < 1 || value > 10) {
      return "ERR RANGE";
    }
    history.record(store, true, skill.clone());
    skill.difficulty = value;
  } else if (field === "target") {
    const value = parser.parseInteger(raw);
    if (value === null) {
      return "ERR ARGS";
    }
    if (value < 1 || value > 1000000) {
      return "ERR RANGE";
    }
    history.record(store, true, skill.clone());
    skill.target = value;
  } else if (field === "status") {
    const idx = statusIndex(raw);
    if (idx < 0) {
      return "ERR STATUS";
    }
    history.record(store, true, skill.clone());
    skill.status = idx;
  } else {
    return "ERR FIELD";
  }
  return "OK SET " + skill.sid + " " + field + " " + raw;
}

function doDel(store, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const sid = tokens[1];
  if (!parser.isIdent(sid, parser.MAX_ID_LEN)) {
    return "ERR ARGS";
  }
  const idx = store.findIndex(sid);
  if (idx < 0) {
    return "ERR NO_ID";
  }
  history.record(store, true, store.skills[idx].clone());
  store.removeAt(idx);
  return "OK DEL " + sid;
}

module.exports = { doAdd, doLog, doSet, doDel };
