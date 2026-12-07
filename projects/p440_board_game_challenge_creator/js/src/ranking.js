"use strict";

function comparePlays(left, right) {
  if (left.total !== right.total) {
    return right.total - left.total;
  }
  if (left.spend !== right.spend) {
    return left.spend - right.spend;
  }
  if (left.pid < right.pid) {
    return -1;
  }
  if (left.pid > right.pid) {
    return 1;
  }
  return 0;
}

function orderedPlays(challenge) {
  const plays = challenge.playOrder.map((pid) => challenge.plays.get(pid));
  plays.sort(comparePlays);
  return plays;
}

function rankLines(challenge, limit) {
  const ordered = orderedPlays(challenge);
  const shown = ordered.slice(0, limit);
  const lines = ["RANK " + challenge.id + " " + shown.length];
  for (let i = 0; i < shown.length; i += 1) {
    const play = shown[i];
    lines.push("ENTRY " + (i + 1) + " " + play.pid + " " + play.total + " " +
      play.spend + " " + play.valid);
  }
  return lines;
}

module.exports = { comparePlays, orderedPlays, rankLines };
