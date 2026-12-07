"use strict";

const LIMITS = {
  sides: [2, 100],
  count: [1, 10],
  seed: [0, 2147483646],
  threshold: [0, 2000],
};
const DEFAULTS = { sides: 6, count: 2, seed: 1, threshold: 0 };
const REPEAT = [1, 50];
const REPORT_K = [1, 10];
const MAX_ROLLS = 2048;
const RNG_MOD = 2147483647;
const RNG_MUL = 48271;

function advance(state, sides) {
  const next = (state * RNG_MUL) % RNG_MOD;
  return { state: next, face: (next % sides) + 1 };
}

function isUniform(values) {
  if (values.length < 2) {
    return false;
  }
  const first = values[0];
  for (const value of values) {
    if (value !== first) {
      return false;
    }
  }
  return true;
}

function isStraight(values) {
  if (values.length < 3) {
    return false;
  }
  const uniq = Array.from(new Set(values)).sort((left, right) => left - right);
  if (uniq.length !== values.length) {
    return false;
  }
  for (let i = 1; i < uniq.length; i += 1) {
    if (uniq[i] !== uniq[i - 1] + 1) {
      return false;
    }
  }
  return true;
}

function tally(values) {
  const counts = Object.create(null);
  for (const value of values) {
    counts[value] = (counts[value] || 0) + 1;
  }
  return counts;
}

function score(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  let result = total * 100;
  if (isUniform(values)) {
    result += 500;
  }
  if (isStraight(values)) {
    result += 300;
  }
  let peak = 0;
  for (const key of Object.keys(tally(values))) {
    peak = Math.max(peak, tally(values)[key]);
  }
  if (peak >= 3) {
    result += 200;
  }
  return result;
}

function describe(values) {
  return {
    sum: values.reduce((acc, value) => acc + value, 0),
    min: Math.min.apply(null, values),
    max: Math.max.apply(null, values),
    distinct: new Set(values).size,
    straight: isStraight(values) ? 1 : 0,
    uniform: isUniform(values) ? 1 : 0,
    score: score(values),
  };
}

function buildRoll(id, values) {
  const record = describe(values);
  record.id = id;
  record.dice = values.slice();
  return record;
}

module.exports = {
  LIMITS, DEFAULTS, REPEAT, REPORT_K, MAX_ROLLS, RNG_MOD, RNG_MUL,
  advance, isUniform, isStraight, tally, score, describe, buildRoll,
};
