"use strict";

const parser = require("./parser");

function scoreOf(unit) {
  let base = unit.hp * 10 + unit.atk * 3 + unit.mov * 2;
  if (unit.active) {
    base += 5;
  }
  return base;
}

function compare(a, b) {
  const sa = scoreOf(a);
  const sb = scoreOf(b);
  if (sa > sb) {
    return true;
  }
  if (sa < sb) {
    return false;
  }
  if (a.uid < b.uid) {
    return true;
  }
  return false;
}

function sortUnits(units) {
  const arr = units.slice();
  for (let i = 1; i < arr.length; i += 1) {
    const key = arr[i];
    let j = i - 1;
    while (j >= 0 && compare(key, arr[j])) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = key;
  }
  return arr;
}

function rank(bf, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const n = parser.parseUInt(args[0]);
  if (n === null) {
    return ["ERR ARGS"];
  }
  if (n > 1000) {
    return ["ERR RANGE"];
  }
  const ranked = sortUnits(bf.live());
  let limit = n;
  if (limit > ranked.length) {
    limit = ranked.length;
  }
  const lines = [];
  let i = 0;
  while (i < limit) {
    const unit = ranked[i];
    lines.push("R " + (i + 1) + " " + unit.uid + " " + scoreOf(unit));
    i += 1;
  }
  lines.push("END " + limit);
  return lines;
}

module.exports = { scoreOf, compare, sortUnits, rank };
