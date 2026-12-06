"use strict";

const {
  clampRange, hasArgs, isIdent, parseInt10, skillIndex, skillName
} = require("./parser");
const { LogRecord } = require("./store");
const { record } = require("./history");

function awardedPoints(base, score) {
  let value = Math.floor((base * score) / 100);
  if (score >= 90) {
    value += 5;
  }
  if (score < 50) {
    value = Math.floor(value / 2);
  }
  return value;
}

function cmdUser(state, stack, args) {
  if (!hasArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  if (!isIdent(args[0])) {
    return ["ERR ID"];
  }
  const level = clampRange(parseInt10(args[1]), 1, 10);
  if (level === null) {
    return ["ERR LEVEL"];
  }
  if (state.findUser(args[0]) !== null) {
    return ["ERR USER_EXISTS"];
  }
  state.addUser(args[0], level);
  record(stack, "USER", null);
  return ["OK USER " + args[0] + " " + String(level)];
}

function cmdExercise(state, stack, args) {
  if (!hasArgs(args, 3)) {
    return ["ERR ARGS"];
  }
  if (!isIdent(args[0])) {
    return ["ERR ID"];
  }
  const skill = skillIndex(args[1]);
  if (skill < 0) {
    return ["ERR SKILL"];
  }
  const difficulty = clampRange(parseInt10(args[2]), 1, 5);
  if (difficulty === null) {
    return ["ERR DIFF"];
  }
  if (state.findExercise(args[0]) !== null) {
    return ["ERR EX_EXISTS"];
  }
  state.addExercise(args[0], skill, difficulty);
  record(stack, "EXERCISE", null);
  return ["OK EXERCISE " + args[0] + " " + skillName(skill) + " " + String(difficulty)];
}

function cmdLog(state, stack, args) {
  if (!hasArgs(args, 3)) {
    return ["ERR ARGS"];
  }
  if (!isIdent(args[0]) || !isIdent(args[1])) {
    return ["ERR ID"];
  }
  const user = state.findUser(args[0]);
  if (user === null) {
    return ["ERR UNKNOWN_USER"];
  }
  const ex = state.findExercise(args[1]);
  if (ex === null) {
    return ["ERR UNKNOWN_EX"];
  }
  const score = clampRange(parseInt10(args[2]), 0, 100);
  if (score === null) {
    return ["ERR SCORE"];
  }
  const gain = awardedPoints(ex.base, score);
  user.attempts += 1;
  user.points += gain;
  user.scoreSum += score;
  if (score > user.best) {
    user.best = score;
  }
  const slot = user.skills[ex.skill];
  slot.attempts += 1;
  slot.points += gain;
  slot.scoreSum += score;
  const rec = new LogRecord(user.uid, ex.eid, ex.skill, score, gain);
  state.appendLog(rec);
  record(stack, "LOG", rec);
  const lines = ["LOG " + user.uid + " " + ex.eid + " " + String(gain) + " " + String(user.points)];
  if (user.goal > 0 && user.points >= user.goal) {
    lines.push("GOAL_MET " + user.uid + " " + String(user.points));
  }
  return lines;
}

function cmdGoal(state, stack, args) {
  if (!hasArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  if (!isIdent(args[0])) {
    return ["ERR ID"];
  }
  const target = clampRange(parseInt10(args[1]), 0, 100000);
  if (target === null) {
    return ["ERR GOAL"];
  }
  const user = state.findUser(args[0]);
  if (user === null) {
    return ["ERR UNKNOWN_USER"];
  }
  const previous = user.goal;
  user.goal = target;
  record(stack, "GOAL", { uid: user.uid, prev: previous });
  return ["OK GOAL " + user.uid + " " + String(target)];
}

module.exports = { awardedPoints, cmdUser, cmdExercise, cmdLog, cmdGoal };
