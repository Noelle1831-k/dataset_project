"use strict";

const ranking = require("./ranking");
const store = require("./store");

function buildings(emp) {
  const rows = [];
  for (const key of store.BUILDING_ORDER) {
    const count = emp.buildings[key];
    if (count > 0) {
      rows.push(`B ${key} ${count}`);
    }
  }
  if (rows.length === 0) {
    rows.push("B NONE 0");
  }
  return rows;
}

function units(emp) {
  const rows = [];
  for (const key of store.UNIT_ORDER) {
    const count = emp.units[key];
    if (count > 0) {
      rows.push(`U ${key} ${count}`);
    }
  }
  if (rows.length === 0) {
    rows.push("U NONE 0");
  }
  return rows;
}

function resources(emp, depth) {
  return [`RES ${emp.gold} ${emp.food} ${emp.wood} ${emp.turn} ${depth}`];
}

function top(emp, k) {
  const rows = ranking.topK(emp, k);
  const lines = [];
  let rank = 1;
  for (const row of rows) {
    lines.push(`T ${rank} ${row[0]} ${row[1]}`);
    rank += 1;
  }
  if (lines.length === 0) {
    lines.push("T NONE 0");
  }
  return lines;
}

function inRange(emp, low, high) {
  const lines = [];
  for (const key of store.BUILDING_ORDER) {
    const count = emp.buildings[key];
    if (count >= low && count <= high) {
      lines.push(`R ${key} ${count}`);
    }
  }
  if (lines.length === 0) {
    lines.push("R NONE 0");
  }
  return lines;
}

module.exports = { buildings, units, resources, top, inRange };
