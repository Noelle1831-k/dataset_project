"use strict";

function compareRank(left, right) {
  if (right.score !== left.score) {
    return right.score - left.score;
  }
  if (left.fid < right.fid) {
    return -1;
  }
  if (left.fid > right.fid) {
    return 1;
  }
  return 0;
}

function ordered(world) {
  const rows = world.fighters.slice();
  rows.sort(compareRank);
  return rows;
}

function top(world, limit) {
  const rows = ordered(world);
  const picked = [];
  let index = 0;
  while (index < rows.length && index < limit) {
    const entry = rows[index];
    picked.push(entry.fid + ":" + entry.score);
    index += 1;
  }
  return picked;
}

function run(world, limit) {
  const picked = top(world, limit);
  if (picked.length === 0) {
    return "OK RANK 0";
  }
  return "OK RANK " + picked.length + " " + picked.join(" ");
}

function bestScore(world) {
  let best = 0;
  for (let index = 0; index < world.fighters.length; index += 1) {
    if (world.fighters[index].score > best) {
      best = world.fighters[index].score;
    }
  }
  return best;
}

module.exports = { compareRank, ordered, top, run, bestScore };
