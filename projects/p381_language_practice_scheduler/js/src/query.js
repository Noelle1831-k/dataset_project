"use strict";

function matches(session, skill, floor) {
  if (session.skill !== skill) {
    return false;
  }
  if (session.priority < floor) {
    return false;
  }
  return true;
}

function compareRows(a, b) {
  if (a.priority !== b.priority) {
    return b.priority - a.priority;
  }
  if (a.minutes !== b.minutes) {
    return a.minutes - b.minutes;
  }
  if (a.sid < b.sid) {
    return -1;
  }
  return a.sid > b.sid ? 1 : 0;
}

function orderRows(rows) {
  return rows.slice().sort(compareRows);
}

function formatRow(session) {
  return [
    "ROW",
    session.sid,
    session.skill,
    String(session.minutes),
    String(session.logged),
    String(session.priority),
  ].join(" ");
}

function runQuery(store, payload) {
  const hits = [];
  for (const session of store.forSkill(payload.skill)) {
    if (matches(session, payload.skill, payload.floor)) {
      hits.push(session);
    }
  }
  const ordered = orderRows(hits);
  const lines = ["LIST " + ordered.length];
  for (const session of ordered) {
    lines.push(formatRow(session));
  }
  return lines;
}

function listAll(store) {
  const ordered = orderRows(store.ordered());
  const lines = ["LIST " + ordered.length];
  for (const session of ordered) {
    lines.push(formatRow(session));
  }
  return lines;
}

module.exports = { matches, compareRows, orderRows, formatRow, runQuery, listAll };
