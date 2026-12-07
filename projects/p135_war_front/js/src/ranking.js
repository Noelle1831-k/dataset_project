"use strict";

const store = require("./store");

function rankedSectors(world) {
  const ordered = world.sectors.slice();
  ordered.sort((left, right) => {
    const delta = store.powerOf(right) - store.powerOf(left);
    if (delta !== 0) {
      return delta;
    }
    return left.id - right.id;
  });
  return ordered;
}

function topLines(world, k) {
  const ordered = rankedSectors(world);
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const lines = [];
  let pos = 1;
  for (const sec of ordered) {
    if (pos > limit) {
      break;
    }
    lines.push("RANK " + pos + " " + sec.id + " " + store.powerOf(sec) + " "
      + store.statusOf(sec));
    pos += 1;
  }
  lines.push("END RANK " + limit);
  return lines;
}

module.exports = { rankedSectors, topLines };
