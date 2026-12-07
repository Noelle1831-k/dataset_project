"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");
const history = require("./history");

function runInit(st, toks) {
  if (toks.length !== 4) {
    return parser.fail("E_ARGS");
  }
  const dice = parser.parseInteger(toks[1]);
  const sides = parser.parseInteger(toks[2]);
  const seed = parser.parseInteger(toks[3]);
  if (dice === null || sides === null || seed === null) {
    return parser.fail("E_ARGS");
  }
  if (dice < 1 || dice > 8 || sides < 2 || sides > 100 || seed < 0 || seed > 2147483646) {
    return parser.fail("E_RANGE");
  }
  store.resetState(st, dice, sides, seed);
  history.recordAction(st, "INIT", "dice=" + dice + " sides=" + sides);
  return "OK INIT dice=" + dice + " sides=" + sides + " seed=" + seed;
}

function runRoll(st, toks) {
  if (!st.ready) {
    return parser.fail("E_STATE");
  }
  if (toks.length !== 2) {
    return parser.fail("E_ARGS");
  }
  const count = parser.parseInteger(toks[1]);
  if (count === null) {
    return parser.fail("E_ARGS");
  }
  if (count < 1 || count > 50) {
    return parser.fail("E_RANGE");
  }
  if (st.rolls.length + count > store.MAX_ROLLS) {
    return parser.fail("E_FULL");
  }
  history.pushSnapshot(st, "ROLL", "count=" + count);
  const lines = [];
  let batchSum = 0;
  for (let k = 0; k < count; k += 1) {
    const dice = [];
    for (let d = 0; d < st.dice; d += 1) {
      dice.push(store.nextValue(st));
    }
    let total = 0;
    for (let d = 0; d < dice.length; d += 1) {
      total += dice[d];
    }
    const verdict = ranking.scoreRoll(dice, total, st.sides);
    const rec = {
      id: st.nextId,
      dice: dice,
      total: total,
      score: verdict.score,
      kind: verdict.kind
    };
    st.nextId += 1;
    st.rolls.push(rec);
    batchSum += total;
    lines.push("ROLL " + rec.id + " " + dice.join(" ") + " TOTAL=" + total +
      " SCORE=" + rec.score + " KIND=" + rec.kind);
  }
  history.recordAction(st, "ROLL", "count=" + count);
  lines.push("OK ROLL n=" + count + " sum=" + batchSum);
  return lines.join("\n");
}

function runDrop(st, toks) {
  if (!st.ready) {
    return parser.fail("E_STATE");
  }
  if (toks.length !== 2) {
    return parser.fail("E_ARGS");
  }
  const rid = parser.parseInteger(toks[1]);
  if (rid === null) {
    return parser.fail("E_ARGS");
  }
  if (rid < 1) {
    return parser.fail("E_RANGE");
  }
  const idx = store.findRoll(st, rid);
  if (idx < 0) {
    return parser.fail("E_NOTFOUND");
  }
  history.pushSnapshot(st, "DROP", "id=" + rid);
  st.rolls.splice(idx, 1);
  history.recordAction(st, "DROP", "id=" + rid);
  return "OK DROP " + rid;
}

module.exports = { runInit, runRoll, runDrop };
