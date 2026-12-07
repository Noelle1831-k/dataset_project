"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function medianOf(values) {
  const arr = values.slice().sort((a, b) => a - b);
  const n = arr.length;
  if (n === 0) {
    return 0;
  }
  if (n % 2 === 1) {
    return arr[Math.floor(n / 2)];
  }
  const lo = arr[Math.floor(n / 2) - 1];
  const hi = arr[Math.floor(n / 2)];
  return Math.floor((lo + hi) / 2);
}

function bestRoll(rolls) {
  if (rolls.length === 0) {
    return null;
  }
  let best = rolls[0];
  for (let i = 1; i < rolls.length; i += 1) {
    if (ranking.better(rolls[i], best)) {
      best = rolls[i];
    }
  }
  return best;
}

function runStats(st, toks) {
  if (!st.ready) {
    return parser.fail("E_STATE");
  }
  if (toks.length !== 1) {
    return parser.fail("E_ARGS");
  }
  const rolls = st.rolls;
  let diceTotal = 0;
  let sumTotal = 0;
  let sumScore = 0;
  for (let i = 0; i < rolls.length; i += 1) {
    diceTotal += rolls[i].dice.length;
    sumTotal += rolls[i].total;
    sumScore += rolls[i].score;
  }
  let mean = 0;
  if (rolls.length > 0) {
    mean = Math.floor(sumTotal / rolls.length);
  }
  const med = medianOf(rolls.map((rec) => rec.total));
  const top = bestRoll(rolls);
  const bestId = top === null ? 0 : top.id;
  const maxTotal = top === null ? 0 : top.total;
  let minTotal = 0;
  if (rolls.length > 0) {
    minTotal = rolls[0].total;
    for (let i = 0; i < rolls.length; i += 1) {
      if (rolls[i].total < minTotal) {
        minTotal = rolls[i].total;
      }
    }
  }
  return "STATS rolls=" + rolls.length + " dice=" + diceTotal + " sum=" + sumTotal +
    " mean=" + mean + " median=" + med + " max=" + maxTotal + " min=" + minTotal +
    " score=" + sumScore + " best=" + bestId + " undos=" + st.undos +
    " dice_count=" + st.dice + " sides=" + st.sides + " next=" + st.nextId;
}

module.exports = { medianOf, bestRoll, runStats };
