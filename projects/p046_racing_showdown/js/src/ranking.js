"use strict";

const parser = require("./parser");

function bestByCar(garage) {
  const table = new Map();
  const order = [];
  for (let i = 0; i < garage.races.length; i += 1) {
    const entry = garage.races[i];
    const cid = entry.id;
    if (!table.has(cid)) {
      table.set(cid, [entry.score, entry.time]);
      order.push(cid);
      continue;
    }
    const row = table.get(cid);
    if (entry.score > row[0]) {
      row[0] = entry.score;
      row[1] = entry.time;
    } else if (entry.score === row[0] && entry.time < row[1]) {
      row[1] = entry.time;
    }
  }
  return [table, order];
}

function rankedRows(garage) {
  const packed = bestByCar(garage);
  const table = packed[0];
  const order = packed[1];
  const rows = [];
  for (let i = 0; i < order.length; i += 1) {
    const row = table.get(order[i]);
    rows.push([order[i], row[0], row[1]]);
  }
  rows.sort((a, b) => {
    if (a[1] !== b[1]) {
      return b[1] - a[1];
    }
    if (a[2] !== b[2]) {
      return a[2] - b[2];
    }
    return a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0;
  });
  return rows;
}

function cmdRank(garage, args) {
  if (args.length !== 1) {
    return "ERR BAD_ARG";
  }
  const k = parser.parseInteger(args[0]);
  if (k === null || k < 1 || k > 50) {
    return "ERR BAD_ARG";
  }
  const rows = rankedRows(garage);
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = [];
  let index = 0;
  while (index < limit) {
    lines.push(index + 1 + " " + rows[index][0] + " " + rows[index][1] + " " + rows[index][2]);
    index += 1;
  }
  lines.push("END RANK " + limit);
  return lines.join("\n");
}

module.exports = { bestByCar, rankedRows, cmdRank };
