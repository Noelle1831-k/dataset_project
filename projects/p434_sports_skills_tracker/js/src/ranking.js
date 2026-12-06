"use strict";

const { progressOf } = require("./store");

function rankCompare(left, right) {
  if (left.totalPoints !== right.totalPoints) {
    return right.totalPoints - left.totalPoints;
  }
  if (left.best !== right.best) {
    return right.best - left.best;
  }
  if (left.totalReps !== right.totalReps) {
    return right.totalReps - left.totalReps;
  }
  if (left.sid < right.sid) {
    return -1;
  }
  if (left.sid > right.sid) {
    return 1;
  }
  return 0;
}

function ranked(store, category) {
  const pool = [];
  for (let i = 0; i < store.skills.length; i += 1) {
    const skill = store.skills[i];
    if (category !== null && skill.category !== category) {
      continue;
    }
    pool.push(skill);
  }
  pool.sort(rankCompare);
  return pool;
}

function topLines(store, k, category) {
  const pool = ranked(store, category);
  const rows = [];
  let limit = k;
  if (limit > pool.length) {
    limit = pool.length;
  }
  for (let pos = 0; pos < limit; pos += 1) {
    const skill = pool[pos];
    rows.push(
      "R " +
        (pos + 1) +
        " " +
        skill.sid +
        " " +
        skill.totalPoints +
        " " +
        skill.best +
        " " +
        progressOf(skill)
    );
  }
  const total = rows.length;
  rows.push("END TOP " + total);
  return rows;
}

function bestId(store) {
  const pool = ranked(store, null);
  if (pool.length === 0) {
    return "-";
  }
  return pool[0].sid;
}

module.exports = { rankCompare, ranked, topLines, bestId };
