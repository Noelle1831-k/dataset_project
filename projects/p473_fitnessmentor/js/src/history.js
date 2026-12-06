"use strict";

const S = require("./store");

function pushUndo(store, kind, payload) {
  if (store.undo.length >= S.MAX_UNDO) {
    store.undo.shift();
  }
  store.undo.push({ kind: kind, payload: payload });
}

function hasUndo(store) {
  return store.undo.length > 0;
}

function dropSession(store, index, memberId) {
  if (index >= 0 && index < store.sessions.length) {
    if (store.sessions[index].member === memberId) {
      store.sessions.splice(index, 1);
      return true;
    }
  }
  for (let i = store.sessions.length - 1; i >= 0; i -= 1) {
    if (store.sessions[i].member === memberId) {
      store.sessions.splice(i, 1);
      return true;
    }
  }
  return false;
}

function dropSessions(store, memberId) {
  const kept = [];
  let removed = 0;
  for (let i = 0; i < store.sessions.length; i += 1) {
    if (store.sessions[i].member === memberId) {
      removed += 1;
    } else {
      kept.push(store.sessions[i]);
    }
  }
  store.sessions = kept;
  for (let i = 0; i < kept.length; i += 1) {
    kept[i].index = i;
  }
  return removed;
}

function undoLast(store) {
  if (store.undo.length === 0) {
    return null;
  }
  const entry = store.undo.pop();
  const kind = entry.kind;
  const payload = entry.payload;
  if (kind === "ADD") {
    const exercise = payload.exercise;
    if (S.findExercise(store, exercise.id) !== null) {
      delete store.exercises[exercise.id];
    }
    return "ADD";
  }
  if (kind === "DEL") {
    const exercise = payload.exercise;
    store.exercises[exercise.id] = exercise;
    return "DEL";
  }
  if (kind === "USER") {
    const member = payload.member;
    const memberId = member.id;
    if (S.findMember(store, memberId) !== null) {
      delete store.members[memberId];
    }
    dropSessions(store, memberId);
    return "USER";
  }
  if (kind === "AVAIL") {
    const member = payload.member;
    member.budget = payload.oldBudget;
    member.hasBudget = payload.oldHasBudget;
    return "AVAIL";
  }
  if (kind === "LOG") {
    const session = payload.session;
    dropSession(store, session.index, session.member);
    return "LOG";
  }
  return null;
}

module.exports = { pushUndo, hasUndo, undoLast, dropSession, dropSessions };
