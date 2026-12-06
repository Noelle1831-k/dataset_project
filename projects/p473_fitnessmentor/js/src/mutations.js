"use strict";

const P = require("./parser");
const S = require("./store");
const H = require("./history");

function cmdAdd(store, toks) {
  if (toks.length !== 7) {
    return ["ERR BAD_ARGS"];
  }
  const exId = toks[1];
  const name = toks[2];
  if (!P.isToken(exId, P.ID_LIMIT)) {
    return ["ERR BAD_ID"];
  }
  if (!P.isToken(name, P.NAME_LIMIT)) {
    return ["ERR BAD_NAME"];
  }
  const minutes = P.parseInteger(toks[5]);
  const intensity = P.parseInteger(toks[6]);
  if (minutes === null || intensity === null) {
    return ["ERR BAD_NUM"];
  }
  if (P.parseChoice(toks[3], P.MUSCLES) === null) {
    return ["ERR BAD_MUSCLE"];
  }
  if (P.parseChoice(toks[4], P.EQUIPS) === null) {
    return ["ERR BAD_EQUIP"];
  }
  if (!P.inRange(minutes, 5, 90) || !P.inRange(intensity, 1, 5)) {
    return ["ERR RANGE"];
  }
  if (S.findExercise(store, exId) !== null) {
    return ["ERR DUP_ID"];
  }
  if (Object.keys(store.exercises).length >= S.MAX_EXERCISES) {
    return ["ERR FULL"];
  }
  const record = S.makeExercise(store, exId, name, toks[3], toks[4], minutes, intensity);
  store.exercises[exId] = record;
  H.pushUndo(store, "ADD", { exercise: record });
  return ["OK ADD " + exId];
}

function cmdDel(store, toks) {
  if (toks.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const exId = toks[1];
  if (!P.isToken(exId, P.ID_LIMIT)) {
    return ["ERR BAD_ID"];
  }
  const record = S.findExercise(store, exId);
  if (record === null) {
    return ["ERR NO_EXERCISE"];
  }
  if (S.countReferences(store, exId) > 0) {
    return ["ERR IN_USE"];
  }
  delete store.exercises[exId];
  H.pushUndo(store, "DEL", { exercise: record });
  return ["OK DEL " + exId];
}

function cmdUser(store, toks) {
  if (toks.length !== 6) {
    return ["ERR BAD_ARGS"];
  }
  const memberId = toks[1];
  const name = toks[2];
  if (!P.isToken(memberId, P.ID_LIMIT)) {
    return ["ERR BAD_ID"];
  }
  if (!P.isToken(name, P.NAME_LIMIT)) {
    return ["ERR BAD_NAME"];
  }
  if (P.parseChoice(toks[3], P.GOALS) === null) {
    return ["ERR BAD_GOAL"];
  }
  const level = P.parseInteger(toks[4]);
  if (level === null) {
    return ["ERR BAD_NUM"];
  }
  if (!P.inRange(level, 1, 5)) {
    return ["ERR RANGE"];
  }
  const mask = P.parseEquipList(toks[5], P.EQUIPS);
  if (mask === null) {
    return ["ERR BAD_EQUIP"];
  }
  if (S.findMember(store, memberId) !== null) {
    return ["ERR DUP_ID"];
  }
  if (Object.keys(store.members).length >= S.MAX_MEMBERS) {
    return ["ERR FULL"];
  }
  const record = S.makeMember(store, memberId, name, toks[3], level, mask);
  store.members[memberId] = record;
  H.pushUndo(store, "USER", { member: record });
  return ["OK USER " + memberId];
}

function cmdAvail(store, toks) {
  if (toks.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  const memberId = toks[1];
  if (!P.isToken(memberId, P.ID_LIMIT)) {
    return ["ERR BAD_ID"];
  }
  const minutes = P.parseInteger(toks[2]);
  if (minutes === null) {
    return ["ERR BAD_NUM"];
  }
  if (!P.inRange(minutes, 5, 240)) {
    return ["ERR RANGE"];
  }
  const member = S.findMember(store, memberId);
  if (member === null) {
    return ["ERR NO_MEMBER"];
  }
  const oldBudget = member.budget;
  const oldHas = member.hasBudget;
  member.budget = minutes;
  member.hasBudget = true;
  H.pushUndo(store, "AVAIL", {
    member: member,
    oldBudget: oldBudget,
    oldHasBudget: oldHas,
  });
  return ["OK AVAIL " + memberId + " " + String(minutes)];
}

function cmdLog(store, toks) {
  if (toks.length !== 5) {
    return ["ERR BAD_ARGS"];
  }
  const memberId = toks[1];
  const exId = toks[2];
  if (!P.isToken(memberId, P.ID_LIMIT) || !P.isToken(exId, P.ID_LIMIT)) {
    return ["ERR BAD_ID"];
  }
  const minutes = P.parseInteger(toks[3]);
  const rpe = P.parseInteger(toks[4]);
  if (minutes === null || rpe === null) {
    return ["ERR BAD_NUM"];
  }
  if (!P.inRange(minutes, 1, 180) || !P.inRange(rpe, 1, 10)) {
    return ["ERR RANGE"];
  }
  if (S.findMember(store, memberId) === null) {
    return ["ERR NO_MEMBER"];
  }
  if (S.findExercise(store, exId) === null) {
    return ["ERR NO_EXERCISE"];
  }
  if (store.sessions.length >= S.MAX_SESSIONS) {
    return ["ERR FULL"];
  }
  const session = {
    member: memberId,
    exercise: exId,
    minutes: minutes,
    rpe: rpe,
    index: store.sessions.length,
  };
  store.sessions.push(session);
  H.pushUndo(store, "LOG", { session: session });
  return ["OK LOG " + memberId + " " + exId];
}

module.exports = { cmdAdd, cmdDel, cmdUser, cmdAvail, cmdLog };
