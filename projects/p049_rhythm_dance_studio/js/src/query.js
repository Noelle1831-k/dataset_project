"use strict";
// Filtering, display, ranking and statistics query router.
const { parseInteger } = require("./parser");
const { bookedCount, findClass, findInstructor } = require("./store");
const { topClasses, topInstructors } = require("./ranking");
const { statsLines } = require("./analytics");

function byId(a, b) {
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function classLine(record) {
  const average = record.sessions > 0 ?
    Math.floor(record.qualitySum / record.sessions) : 0;
  return "CLASS " + record.id + " " + record.title + " " + record.instructorId +
    " price=" + String(record.price) + " cap=" + String(record.capacity) +
    " booked=" + String(bookedCount(record)) + " sessions=" + String(record.sessions) +
    " revenue=" + String(record.revenue) + " avg=" + String(average);
}

function instructorLine(record) {
  const average = record.sessions > 0 ?
    Math.floor(record.qualitySum / record.sessions) : 0;
  return "INSTRUCTOR " + record.id + " " + record.name + " skill=" +
    String(record.skill) + " rate=" + String(record.rate) + " sessions=" +
    String(record.sessions) + " revenue=" + String(record.revenue) +
    " avg=" + String(average);
}

function listClasses(state, mode) {
  if (!["ALL", "AVAILABLE", "FULL"].includes(mode)) {
    return ["ERR SYNTAX"];
  }
  const rows = [];
  for (const record of state.classes.slice().sort(byId)) {
    const used = bookedCount(record);
    if (mode === "AVAILABLE" && used >= record.capacity) {
      continue;
    }
    if (mode === "FULL" && used < record.capacity) {
      continue;
    }
    rows.push(classLine(record));
  }
  return ["LIST CLASSES " + mode + " count=" + String(rows.length)].concat(rows);
}

function listInstructors(state, mode) {
  if (!["ALL", "IDLE", "ACTIVE"].includes(mode)) {
    return ["ERR SYNTAX"];
  }
  const rows = [];
  for (const record of state.instructors.slice().sort(byId)) {
    if (mode === "IDLE" && record.sessions !== 0) {
      continue;
    }
    if (mode === "ACTIVE" && record.sessions === 0) {
      continue;
    }
    rows.push(instructorLine(record));
  }
  return ["LIST INSTRUCTORS " + mode + " count=" + String(rows.length)].concat(rows);
}

function handleQuery(state, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  if (args[0] === "STATS" && args.length === 1) {
    return statsLines(state);
  }
  if (args[0] === "SHOW" && args.length === 3) {
    if (args[1] === "CLASS") {
      const record = findClass(state, args[2]);
      return record === null ? ["ERR NOT_FOUND"] : [classLine(record)];
    }
    if (args[1] === "INSTRUCTOR") {
      const record = findInstructor(state, args[2]);
      return record === null ? ["ERR NOT_FOUND"] : [instructorLine(record)];
    }
    return ["ERR SYNTAX"];
  }
  if (args[0] === "LIST" && (args.length === 2 || args.length === 3)) {
    const mode = args.length === 2 ? "ALL" : args[2];
    if (args[1] === "CLASSES") {
      return listClasses(state, mode);
    }
    if (args[1] === "INSTRUCTORS") {
      return listInstructors(state, mode);
    }
    return ["ERR SYNTAX"];
  }
  if (args[0] === "TOP" && args.length === 3) {
    const count = parseInteger(args[2], 1, 20);
    if (count === null) {
      return ["ERR RANGE"];
    }
    if (args[1] === "CLASSES") {
      return topClasses(state, count);
    }
    if (args[1] === "INSTRUCTORS") {
      return topInstructors(state, count);
    }
    return ["ERR SYNTAX"];
  }
  return ["ERR SYNTAX"];
}

module.exports = { handleQuery, classLine, instructorLine, listClasses, listInstructors };
