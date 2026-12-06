"use strict";

const { parseIntStrict, parseEquip, parseMuscle } = require("./parser");

function rowOf(ex) {
  return ex.exid + " " + ex.name + " " + ex.muscle + " " + String(ex.intensity);
}

function filterExercises(store, field, value) {
  const ids = store.sortedIds();
  if (field === "all") {
    return ids.map((exid) => store.exercises[exid]);
  }
  let keep = null;
  if (field === "muscle") {
    const muscle = parseMuscle(value);
    if (muscle === null) {
      return null;
    }
    keep = (ex) => ex.muscle === muscle;
  } else if (field === "equip") {
    const equip = parseEquip(value);
    if (equip === null) {
      return null;
    }
    keep = (ex) => ex.equip === equip;
  } else if (field === "intensity") {
    const level = parseIntStrict(value);
    if (level === null || level < 1 || level > 5) {
      return null;
    }
    keep = (ex) => ex.intensity === level;
  } else {
    return null;
  }
  const out = [];
  let i = 0;
  while (i < ids.length) {
    const ex = store.exercises[ids[i]];
    if (keep(ex)) {
      out.push(ex);
    }
    i += 1;
  }
  return out;
}

function listCommand(store, tokens) {
  let rows = null;
  if (tokens.length === 2) {
    if (tokens[1] !== "all") {
      return ["ERR ARG"];
    }
    rows = filterExercises(store, "all", null);
  } else if (tokens.length === 3) {
    const field = tokens[1];
    if (field !== "muscle" && field !== "equip" && field !== "intensity") {
      return ["ERR ARG"];
    }
    rows = filterExercises(store, field, tokens[2]);
    if (rows === null) {
      if (field === "muscle") {
        return ["ERR MUSCLE"];
      }
      if (field === "equip") {
        return ["ERR EQUIP"];
      }
      return ["ERR ARG"];
    }
  } else {
    return ["ERR ARG"];
  }
  const lines = ["LIST " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rowOf(rows[i]));
  }
  return lines;
}

module.exports = { rowOf, filterExercises, listCommand };
