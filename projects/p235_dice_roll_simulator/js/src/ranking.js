"use strict";

const parser = require("./parser");
const store = require("./store");

function sortedFaces(dice) {
  const arr = dice.slice();
  for (let i = 1; i < arr.length; i += 1) {
    const cur = arr[i];
    let j = i - 1;
    while (j >= 0 && arr[j] > cur) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
  }
  return arr;
}

function isStraight(arr) {
  let i = 1;
  while (i < arr.length) {
    if (arr[i] !== arr[i - 1] + 1) {
      return false;
    }
    i += 1;
  }
  return true;
}

function scoreRoll(dice, total, sides) {
  const arr = sortedFaces(dice);
  const n = arr.length;
  if (n >= 2 && arr[0] === arr[n - 1]) {
    return { score: total * 10 + n * sides * 5, kind: "UNIFORM" };
  }
  if (n >= 3 && isStraight(arr)) {
    return { score: total * 10 + 25 + n * 3, kind: "STRAIGHT" };
  }
  if (total * 5 >= 4 * n * sides) {
    return { score: total * 10 + 15, kind: "HIGH" };
  }
  return { score: total * 10, kind: "PLAIN" };
}

function better(a, b) {
  if (a.score !== b.score) {
    return a.score > b.score;
  }
  if (a.total !== b.total) {
    return a.total > b.total;
  }
  return a.id < b.id;
}

function rankRolls(rolls, k) {
  const arr = rolls.slice();
  const n = arr.length;
  for (let i = 0; i < n; i += 1) {
    let pick = i;
    for (let j = i + 1; j < n; j += 1) {
      if (better(arr[j], arr[pick])) {
        pick = j;
      }
    }
    if (pick !== i) {
      const tmp = arr[i];
      arr[i] = arr[pick];
      arr[pick] = tmp;
    }
  }
  return arr.slice(0, k);
}

function runRank(st, toks) {
  if (!st.ready) {
    return parser.fail("E_STATE");
  }
  if (toks.length !== 2) {
    return parser.fail("E_ARGS");
  }
  const k = parser.parseInteger(toks[1]);
  if (k === null) {
    return parser.fail("E_ARGS");
  }
  if (k < 1 || k > store.MAX_ROLLS) {
    return parser.fail("E_RANGE");
  }
  const chosen = rankRolls(st.rolls, k);
  const lines = [];
  for (let pos = 0; pos < chosen.length; pos += 1) {
    const rec = chosen[pos];
    lines.push("RANK " + (pos + 1) + " " + rec.id + " " + rec.score + " " +
      rec.total + " KIND=" + rec.kind);
  }
  lines.push("OK RANK k=" + chosen.length);
  return lines.join("\n");
}

module.exports = { sortedFaces, isStraight, scoreRoll, better, rankRolls, runRank };
