"use strict";

const { GEN_RULES, OPS, parseIdentifier, parseInteger, parseRule } = require("./parser");
const { MAX_HINTS, MAX_LEVELS, Level } = require("./store");
const history = require("./history");

function createLevel(store, toks) {
  if (toks.length !== 7) {
    return ["ERR SYNTAX"];
  }
  const lid = parseIdentifier(toks[1]);
  const gen = parseRule(toks[2], GEN_RULES);
  const op = parseRule(toks[3], OPS);
  const a = parseInteger(toks[4]);
  const b = parseInteger(toks[5]);
  const n = parseInteger(toks[6]);
  if (lid === null || a === null || b === null || n === null) {
    return ["ERR SYNTAX"];
  }
  if (gen === null || op === null) {
    return ["ERR BAD_RULE"];
  }
  if (a < 0 || a > 1000 || b < 0 || b > 1000 || n < 1 || n > 60) {
    return ["ERR RANGE"];
  }
  if (store.has(lid)) {
    return ["ERR DUP_ID"];
  }
  if (store.count() >= MAX_LEVELS) {
    return ["ERR LIMIT"];
  }
  const level = new Level(lid, gen, op, a, b, n);
  store.add(level);
  history.push(store, "LEVEL", lid, null);
  return ["LEVEL " + lid + " ready"];
}

function answerLevel(store, toks) {
  if (toks.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const lid = parseIdentifier(toks[1]);
  const value = parseInteger(toks[2]);
  if (lid === null || value === null) {
    return ["ERR SYNTAX"];
  }
  if (value < 0) {
    return ["ERR BAD_VALUE"];
  }
  const level = store.get(lid);
  if (level === null) {
    return ["ERR NO_LEVEL"];
  }
  if (level.solved) {
    return ["ERR SOLVED"];
  }
  const snap = level.snapshot();
  if (value === level.answer) {
    let points = 100 + 10 * level.n - 25 * level.hints - 8 * level.attempts;
    if (points < 1) {
      points = 1;
    }
    level.solved = true;
    level.score = points;
    history.push(store, "ANSWER", lid, snap);
    const total = store.totals().score;
    return ["CORRECT " + lid + " " + points + " answer=" + level.answer + " total=" + total];
  }
  level.attempts += 1;
  history.push(store, "ANSWER", lid, snap);
  return ["WRONG " + lid + " " + level.attempts];
}

function requestHint(store, toks) {
  if (toks.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const lid = parseIdentifier(toks[1]);
  if (lid === null) {
    return ["ERR SYNTAX"];
  }
  const level = store.get(lid);
  if (level === null) {
    return ["ERR NO_LEVEL"];
  }
  if (level.solved) {
    return ["ERR SOLVED"];
  }
  if (level.hints >= MAX_HINTS) {
    return ["ERR HINT_LIMIT"];
  }
  const snap = level.snapshot();
  level.hints += 1;
  history.push(store, "HINT", lid, snap);
  let body;
  if (level.hints === 1) {
    body = "GEN=" + level.gen + " OP=" + level.op + " N=" + level.n;
  } else if (level.hints === 2) {
    const parity = level.answer % 2 === 0 ? "EVEN" : "ODD";
    body = "PARITY=" + parity + " DIGITS=" + String(level.answer).length;
  } else {
    body = "MOD100=" + (level.answer % 100);
  }
  return ["HINT " + lid + " " + level.hints + " " + body];
}

module.exports = { createLevel, answerLevel, requestHint };
