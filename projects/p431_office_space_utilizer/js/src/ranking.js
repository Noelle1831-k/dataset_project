"use strict";

const parser = require("./parser");

function compareRooms(a, b) {
  const left = a.bps();
  const right = b.bps();
  if (left !== right) {
    return right - left;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function rankRooms(rooms) {
  const copy = rooms.slice();
  copy.sort(compareRooms);
  return copy;
}

function rankLine(store, parts) {
  if (parts.length !== 2) {
    return "ERR ARG";
  }
  const limit = parser.parsePositiveInt(parts[1], 1, 1000);
  if (limit === null) {
    return "ERR RANGE";
  }
  const ordered = rankRooms(store.rooms());
  const shown = ordered.slice(0, limit);
  const lines = ["RANK " + shown.length];
  for (let i = 0; i < shown.length; i += 1) {
    lines.push(i + 1 + " " + shown[i].id + " " + shown[i].zone + " " + shown[i].bps());
  }
  return lines.join("\n");
}

module.exports = { compareRooms, rankRooms, rankLine };
