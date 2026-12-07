"use strict";

const store = require("./store");

function score(room) {
  return room.gold * 3 + room.depth * 2 + room.key * 5 - room.ehp;
}

function rankedIds(state) {
  const rooms = [];
  const ids = store.allIds(state);
  for (let i = 0; i < ids.length; i += 1) {
    rooms.push(store.lookup(state, ids[i]));
  }
  rooms.sort(function (left, right) {
    const leftScore = score(left);
    const rightScore = score(right);
    if (leftScore !== rightScore) {
      return rightScore > leftScore ? 1 : -1;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const rows = [];
  for (let i = 0; i < rooms.length; i += 1) {
    rows.push([rooms[i].id, score(rooms[i])]);
  }
  return rows;
}

function top(state, limit) {
  const rows = rankedIds(state);
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

function topLine(state, limit) {
  const rows = top(state, limit);
  const count = rows.length;
  if (count === 0) {
    return "TOP n=0 -";
  }
  const parts = [];
  for (let i = 0; i < count; i += 1) {
    parts.push(rows[i][0] + ":" + rows[i][1]);
  }
  return "TOP n=" + count + " " + parts.join(" ");
}

module.exports = {
  score,
  rankedIds,
  top,
  topLine,
};
