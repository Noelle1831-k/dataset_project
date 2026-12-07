"use strict";

function collectScores(garage) {
  const scores = [];
  for (let i = 0; i < garage.races.length; i += 1) {
    scores.push(garage.races[i].score);
  }
  return scores;
}

function scoreBounds(scores) {
  if (scores.length === 0) {
    return [0, 0];
  }
  let best = scores[0];
  let worst = scores[0];
  for (let i = 0; i < scores.length; i += 1) {
    const value = scores[i];
    if (value > best) {
      best = value;
    }
    if (value < worst) {
      worst = value;
    }
  }
  return [best, worst];
}

function scoreMean(scores) {
  if (scores.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < scores.length; i += 1) {
    total += scores[i];
  }
  return Math.floor(total / scores.length);
}

function formatStats(garage) {
  const scores = collectScores(garage);
  const totals = garage.totals();
  const bounds = scoreBounds(scores);
  const mean = scoreMean(scores);
  return (
    "STATS cars=" +
    totals[0] +
    " races=" +
    totals[1] +
    " best=" +
    bounds[0] +
    " worst=" +
    bounds[1] +
    " mean=" +
    mean +
    " upgrades=" +
    totals[2] +
    " feats=" +
    totals[3]
  );
}

function cmdStats(garage, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARG";
  }
  return formatStats(garage);
}

module.exports = { collectScores, scoreBounds, scoreMean, formatStats, cmdStats };
