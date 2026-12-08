// Statistical rollups and canonical output formatters.
const search = require("./search");

function rollup(dungeon) {
  const rooms = search.filledRooms(dungeon);
  const filled = rooms.length;
  let threatSum = 0;
  let rewardSum = 0;
  for (const row of rooms) {
    threatSum += row.room.threat;
    rewardSum += row.room.reward;
  }
  let threatAvg = 0;
  let rewardAvg = 0;
  if (filled > 0) {
    threatAvg = Math.floor(threatSum / filled);
    rewardAvg = Math.floor(rewardSum / filled);
  }
  return { depth: dungeon.depth, filled, threatSum, rewardSum, threatAvg, rewardAvg };
}

function balanceBp(threatSum, rewardSum) {
  const total = threatSum + rewardSum;
  if (total === 0) {
    return 0;
  }
  return Math.floor((threatSum * 10000) / total);
}

function riskyCount(dungeon, threshold) {
  return search.filterRooms(dungeon, threshold, 100).length;
}

function meanScore(scores) {
  let total = 0;
  let count = 0;
  for (const value of scores) {
    total += value;
    count += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function fmtState(dungeon) {
  const fields = [
    "STATE " + dungeon.ident,
    "depth=" + dungeon.depth,
    "gold=" + dungeon.gold,
    "runs=" + dungeon.runs,
    "score=" + dungeon.lastScore,
    "cleared=" + dungeon.totalCleared,
    "filled=" + dungeon.filledCount(),
  ];
  return fields.join(" ");
}

function fmtStats(counts) {
  let best = "-";
  let bestScore = 0;
  if (counts.best !== null && counts.best !== undefined) {
    best = counts.best;
    bestScore = counts.bestScore;
  }
  const fields = [
    "STATS dungeons=" + counts.dungeons,
    "runs=" + counts.runs,
    "cleared=" + counts.cleared,
    "best=" + best,
    "best_score=" + bestScore,
    "mean=" + counts.mean,
    "median=" + counts.median,
  ];
  return fields.join(" ");
}

module.exports = {
  rollup,
  balanceBp,
  riskyCount,
  meanScore,
  medianScore,
  fmtState,
  fmtStats,
};
