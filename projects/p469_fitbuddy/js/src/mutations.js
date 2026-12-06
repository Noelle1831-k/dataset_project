"use strict";

const history = require("./history");
const { Exercise, Log } = require("./store");
const {
  arity, inRange, parseIntStrict, parseEquip, parseGoal,
  parseLevel, parseMuscle, validId
} = require("./parser");

function num(tokens, index) {
  if (index >= tokens.length) {
    return null;
  }
  return parseIntStrict(tokens[index]);
}

function addExercise(store, tokens) {
  if (!arity(tokens, 9)) {
    return ["ERR ARG"];
  }
  const exid = tokens[1];
  if (!validId(exid)) {
    return ["ERR ID"];
  }
  const name = tokens[2];
  if (name.length < 1 || name.length > 24) {
    return ["ERR ARG"];
  }
  const muscle = parseMuscle(tokens[3]);
  if (muscle === null) {
    return ["ERR MUSCLE"];
  }
  const equip = parseEquip(tokens[4]);
  if (equip === null) {
    return ["ERR EQUIP"];
  }
  const numbers = [num(tokens, 5), num(tokens, 6), num(tokens, 7), num(tokens, 8)];
  for (let i = 0; i < numbers.length; i += 1) {
    if (numbers[i] === null) {
      return ["ERR ARG"];
    }
  }
  const intensity = numbers[0];
  const minutes = numbers[1];
  const sets = numbers[2];
  const cal = numbers[3];
  if (!inRange(intensity, 1, 5)) {
    return ["ERR RANGE"];
  }
  if (!inRange(minutes, 5, 180)) {
    return ["ERR RANGE"];
  }
  if (!inRange(sets, 1, 10)) {
    return ["ERR RANGE"];
  }
  if (!inRange(cal, 0, 500)) {
    return ["ERR RANGE"];
  }
  if (store.get(exid) !== null) {
    return ["ERR DUP"];
  }
  const ex = new Exercise(exid, name, muscle, equip, intensity, minutes, sets, cal);
  store.add(ex);
  history.push(store, history.recordAdd(ex));
  return ["OK ADDEX " + exid];
}

function updateExercise(store, tokens) {
  if (!arity(tokens, 6)) {
    return ["ERR ARG"];
  }
  const numbers = [num(tokens, 2), num(tokens, 3), num(tokens, 4), num(tokens, 5)];
  for (let i = 0; i < numbers.length; i += 1) {
    if (numbers[i] === null) {
      return ["ERR ARG"];
    }
  }
  const intensity = numbers[0];
  const minutes = numbers[1];
  const sets = numbers[2];
  const cal = numbers[3];
  if (!inRange(intensity, 1, 5) || !inRange(minutes, 5, 180)) {
    return ["ERR RANGE"];
  }
  if (!inRange(sets, 1, 10) || !inRange(cal, 0, 500)) {
    return ["ERR RANGE"];
  }
  const exid = tokens[1];
  if (!validId(exid)) {
    return ["ERR ID"];
  }
  const ex = store.get(exid);
  if (ex === null) {
    return ["ERR NOEX"];
  }
  history.push(store, history.recordUpdate(ex.snapshot()));
  ex.intensity = intensity;
  ex.minutes = minutes;
  ex.sets = sets;
  ex.cal = cal;
  return ["OK UPDEX " + exid];
}

function deleteExercise(store, tokens) {
  if (!arity(tokens, 2)) {
    return ["ERR ARG"];
  }
  const exid = tokens[1];
  if (!validId(exid)) {
    return ["ERR ID"];
  }
  const ex = store.get(exid);
  if (ex === null) {
    return ["ERR NOEX"];
  }
  history.push(store, history.recordDelete(ex));
  store.remove(exid);
  return ["OK DELEX " + exid];
}

function setGoal(store, tokens) {
  if (!arity(tokens, 4)) {
    return ["ERR ARG"];
  }
  const goal = parseGoal(tokens[1]);
  if (goal === null) {
    return ["ERR GOAL"];
  }
  const level = parseLevel(tokens[2]);
  if (level === null) {
    return ["ERR LEVEL"];
  }
  const equip = parseEquip(tokens[3]);
  if (equip === null) {
    return ["ERR EQUIP"];
  }
  history.push(store, history.recordGoal(store.goal, store.level, store.equip));
  store.setGoal(goal, level, equip);
  return ["OK GOAL " + goal + " " + tokens[2] + " " + tokens[3]];
}

function logSession(store, tokens) {
  if (!arity(tokens, 4)) {
    return ["ERR ARG"];
  }
  const day = num(tokens, 1);
  const minutes = num(tokens, 3);
  if (day === null || minutes === null) {
    return ["ERR ARG"];
  }
  if (!inRange(day, 1, 366) || !inRange(minutes, 1, 300)) {
    return ["ERR RANGE"];
  }
  const exid = tokens[2];
  if (!validId(exid)) {
    return ["ERR ID"];
  }
  const ex = store.get(exid);
  if (ex === null) {
    return ["ERR NOEX"];
  }
  const kcal = Math.floor((ex.cal * minutes) / 30);
  const log = new Log(day, exid, minutes, kcal);
  store.logs.push(log);
  history.push(store, history.recordLog(log));
  return ["OK LOG " + String(day) + " " + exid + " " + String(kcal)];
}

module.exports = {
  addExercise, updateExercise, deleteExercise, setGoal, logSession
};
