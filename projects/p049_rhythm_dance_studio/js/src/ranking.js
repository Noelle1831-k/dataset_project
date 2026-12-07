"use strict";
// Deterministic multi-key ranking and top-K formatting.
const { bookedCount } = require("./store");

function classOrder(a, b) {
  if (a.revenue !== b.revenue) {
    return b.revenue - a.revenue;
  }
  if (a.sessions !== b.sessions) {
    return b.sessions - a.sessions;
  }
  return a.id < b.id ? -1 : (a.id > b.id ? 1 : 0);
}

function instructorOrder(a, b) {
  if (a.revenue !== b.revenue) {
    return b.revenue - a.revenue;
  }
  if (a.sessions !== b.sessions) {
    return b.sessions - a.sessions;
  }
  return a.id < b.id ? -1 : (a.id > b.id ? 1 : 0);
}

function topClasses(state, limit) {
  const rows = state.classes.slice().sort(classOrder);
  const chosen = rows.slice(0, Math.min(limit, rows.length));
  const lines = ["TOP CLASSES count=" + String(chosen.length)];
  let position = 0;
  for (const record of chosen) {
    position += 1;
    lines.push("CLASS_RANK " + String(position) + " " + record.id +
      " revenue=" + String(record.revenue) + " sessions=" + String(record.sessions) +
      " booked=" + String(bookedCount(record)));
  }
  return lines;
}

function topInstructors(state, limit) {
  const rows = state.instructors.slice().sort(instructorOrder);
  const chosen = rows.slice(0, Math.min(limit, rows.length));
  const lines = ["TOP INSTRUCTORS count=" + String(chosen.length)];
  let position = 0;
  for (const record of chosen) {
    position += 1;
    lines.push("INSTRUCTOR_RANK " + String(position) + " " + record.id +
      " revenue=" + String(record.revenue) + " sessions=" + String(record.sessions) +
      " skill=" + String(record.skill));
  }
  return lines;
}

module.exports = { classOrder, instructorOrder, topClasses, topInstructors };
