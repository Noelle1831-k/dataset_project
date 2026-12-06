"use strict";

const { parseIntStrict } = require("./parser");

const RANK_LIMIT = 1000;

function score(trip) {
  return trip.rating * 10 + trip.days * 2 + Math.floor(trip.cost / 1000);
}

function outranks(left, right) {
  const leftScore = score(left);
  const rightScore = score(right);
  if (leftScore !== rightScore) {
    return leftScore > rightScore;
  }
  return left.id < right.id;
}

function ranked(store) {
  const result = store.all();
  for (let i = 1; i < result.length; i += 1) {
    const probe = result[i];
    let j = i - 1;
    while (j >= 0 && outranks(probe, result[j])) {
      result[j + 1] = result[j];
      j -= 1;
    }
    result[j + 1] = probe;
  }
  return result;
}

function renderRank(store, argv) {
  if (argv.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parseIntStrict(argv[0]);
  if (limit === null) {
    return ["ERR SYNTAX"];
  }
  if (limit < 1 || limit > RANK_LIMIT) {
    return ["ERR RANGE"];
  }
  const ordered = ranked(store);
  const take = Math.min(limit, ordered.length);
  const lines = [`RANK ${take}`];
  let index = 1;
  while (index <= take) {
    const trip = ordered[index - 1];
    lines.push(`R ${index} ${trip.id} ${score(trip)}`);
    index += 1;
  }
  return lines;
}

module.exports = { RANK_LIMIT, score, outranks, ranked, renderRank };
