"use strict";

// Integer aggregate statistics and report formatting.

function hitRateBp(hits, shots) {
  if (shots <= 0) {
    return 0;
  }
  return Math.floor((hits * 10000) / shots);
}

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function bestTarget(targets) {
  let best = null;
  for (let i = 0; i < targets.length; i += 1) {
    const target = targets[i];
    if (best === null) {
      best = target;
      continue;
    }
    if (target.score > best.score) {
      best = target;
    } else if (target.score === best.score && target.id < best.id) {
      best = target;
    }
  }
  if (best === null) {
    return 0;
  }
  return best.id;
}

function buildStats(game) {
  const total = game.targets.length;
  const scores = game.targets.map((row) => row.score);
  let totalScore = 0;
  for (let i = 0; i < scores.length; i += 1) {
    totalScore += scores[i];
  }
  let avg = 0;
  if (total > 0) {
    avg = Math.floor(totalScore / total);
  }
  const xp = game.baseXp + Math.floor(game.score / 10);
  return [
    "TARGETS " + total,
    "ACTIVE " + game.alive(),
    "KILLED " + game.killed(),
    "SHOTS " + game.shots,
    "HITS " + game.hits,
    "HITRATE " + hitRateBp(game.hits, game.shots),
    "SCORE " + game.score,
    "AVG " + avg,
    "MEDIAN " + medianScore(scores),
    "BEST " + bestTarget(game.targets),
    "XP " + xp,
  ];
}

function cmdStats(game, toks) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (toks.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  return buildStats(game);
}

module.exports = { hitRateBp, medianScore, bestTarget, buildStats, cmdStats };
