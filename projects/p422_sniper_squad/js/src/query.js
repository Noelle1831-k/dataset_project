"use strict";

// Filtering, range scans and per-target inspection.

const parser = require("./parser");

function targetLine(target) {
  return (
    target.id +
    " " +
    target.name +
    " " +
    target.dist +
    " " +
    target.priority +
    " " +
    target.hp +
    " " +
    target.score
  );
}

function selectRange(targets, lo, hi) {
  const rows = [];
  for (let i = 0; i < targets.length; i += 1) {
    const target = targets[i];
    if (target.dist >= lo && target.dist <= hi) {
      rows.push(target);
    }
  }
  return rows;
}

function orderByDistance(rows) {
  rows.sort((left, right) => {
    if (left.dist !== right.dist) {
      return left.dist - right.dist;
    }
    return left.id - right.id;
  });
  return rows;
}

function cmdQuery(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (toks.length !== 3) {
    return ["ERR BAD_ARGS"];
  }
  const lo = parser.parseIntStrict(toks[1]);
  const hi = parser.parseIntStrict(toks[2]);
  if (lo === null || hi === null) {
    return ["ERR BAD_ARGS"];
  }
  if (!parser.inRange(lo, 0, 10000) || !parser.inRange(hi, 0, 10000)) {
    return ["ERR RANGE"];
  }
  if (lo > hi) {
    return ["ERR RANGE"];
  }
  const rows = orderByDistance(selectRange(game.targets, lo, hi));
  const out = ["COUNT " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    out.push(targetLine(rows[i]));
  }
  return out;
}

function cmdStatus(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (toks.length !== 2) {
    return ["ERR BAD_ARGS"];
  }
  const id = parser.parseIntStrict(toks[1]);
  if (!parser.inRange(id, 1, 1000000)) {
    return ["ERR BAD_ID"];
  }
  const target = game.find(id);
  if (target === null) {
    return ["ERR NO_TARGET"];
  }
  let state = "ACTIVE";
  if (target.hp <= 0) {
    state = "KILLED";
  }
  return [
    target.id +
      " " +
      target.name +
      " " +
      target.dist +
      " " +
      target.priority +
      " " +
      target.hp +
      " " +
      target.shots +
      " " +
      target.hits +
      " " +
      target.score +
      " " +
      state,
  ];
}

module.exports = { targetLine, selectRange, orderByDistance, cmdQuery, cmdStatus };
