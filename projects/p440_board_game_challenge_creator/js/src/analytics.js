"use strict";

function collectTotals(challenge) {
  let totalScore = 0;
  let totalSpend = 0;
  let validCount = 0;
  let best = 0;
  let worst = 0;
  for (let i = 0; i < challenge.playOrder.length; i += 1) {
    const play = challenge.plays.get(challenge.playOrder[i]);
    totalScore += play.total;
    totalSpend += play.spend;
    if (play.valid === 1) {
      validCount += 1;
    }
    if (i === 0 || play.total > best) {
      best = play.total;
    }
    if (i === 0 || play.total < worst) {
      worst = play.total;
    }
  }
  return { totalScore, totalSpend, validCount, best, worst };
}

function statsLines(challenge) {
  const plays = challenge.playOrder.length;
  const totals = collectTotals(challenge);
  let avgTotal = 0;
  let avgSpend = 0;
  if (plays > 0) {
    avgTotal = Math.floor(totals.totalScore / plays);
    avgSpend = Math.floor(totals.totalSpend / plays);
  }
  let requiredCount = 0;
  for (let i = 0; i < challenge.missionOrder.length; i += 1) {
    requiredCount += challenge.missions.get(challenge.missionOrder[i]).required;
  }
  const line = "STATS " + challenge.id + " " + plays + " " + totals.validCount + " " +
    avgTotal + " " + avgSpend + " " + totals.best + " " + totals.worst + " " +
    challenge.missionOrder.length + " " + requiredCount;
  return [line];
}

module.exports = { collectTotals, statsLines };
