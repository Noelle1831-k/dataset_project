"use strict";

const { playPoints } = require("./store");

function medianValue(ordered) {
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[mid];
  }
  return ordered[mid - 1];
}

function statsLines(match) {
  const plays = match.plays;
  const points = playPoints(match);
  const fouls = match.fouls;
  const ordered = match.playLog.slice().sort((a, b) => a - b);
  const peak = ordered.length > 0 ? ordered[ordered.length - 1] : 0;
  const mean = plays > 0 ? Math.floor(points / plays) : 0;
  const median = medianValue(ordered);
  const denom = plays + fouls;
  const rate = denom > 0 ? Math.floor((fouls * 10000) / denom) : 0;
  const line = "STATS plays=" + plays + " points=" + points +
    " fouls=" + fouls + " mean=" + mean + " median=" + median +
    " max=" + peak + " foul_bps=" + rate;
  return [line];
}

module.exports = { medianValue, statsLines };
