"use strict";

const parser = require("./parser");

function tritonePairs(intervals) {
  let count = 0;
  for (let left = 0; left < intervals.length; left += 1) {
    for (let right = left + 1; right < intervals.length; right += 1) {
      if ((intervals[right] - intervals[left]) % 12 === 6) {
        count += 1;
      }
    }
  }
  return count;
}

function secondGaps(intervals) {
  let count = 0;
  for (let index = 1; index < intervals.length; index += 1) {
    const gap = intervals[index] - intervals[index - 1];
    if (gap <= 2) {
      count += 1;
    }
  }
  return count;
}

function tensionScore(root, quality) {
  const intervals = parser.QUALITIES[quality];
  const span = intervals[intervals.length - 1] - intervals[0];
  let score = 4 * intervals.length;
  score += 3 * tritonePairs(intervals);
  score += 2 * span;
  score -= secondGaps(intervals);
  score += (root * 7) % 5;
  return score;
}

function rank(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const top = parser.parseInteger(args[0], 1, 64);
  if (top === null) {
    return ["ERR RANGE"];
  }
  const scored = [];
  for (let index = 0; index < store.count(); index += 1) {
    const step = store.steps[index];
    scored.push({ score: tensionScore(step.root, step.quality), id: step.id, pos: index });
  }
  scored.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.id < right.id) {
      return -1;
    }
    return left.id > right.id ? 1 : 0;
  });
  const rows = [];
  const limit = top < scored.length ? top : scored.length;
  for (let offset = 0; offset < limit; offset += 1) {
    const row = scored[offset];
    rows.push(row.pos + " " + row.id + " " + row.score);
  }
  return ["RANK " + rows.length].concat(rows).concat(["END"]);
}

module.exports = { tritonePairs, secondGaps, tensionScore, rank };
