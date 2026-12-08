"use strict";

function passes(vig, minScore, maxHeat) {
  if (vig.score < minScore) {
    return false;
  }
  if (vig.heat > maxHeat) {
    return false;
  }
  return true;
}

function filterRoster(roster, minScore, maxHeat) {
  const picked = [];
  for (let i = 0; i < roster.length; i += 1) {
    if (passes(roster[i], minScore, maxHeat)) {
      picked.push(roster[i]);
    }
  }
  return picked;
}

function compareVigilantes(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.captures !== b.captures) {
    return b.captures - a.captures;
  }
  if (a.skill !== b.skill) {
    return b.skill - a.skill;
  }
  if (a.stealth !== b.stealth) {
    return b.stealth - a.stealth;
  }
  if (a.vid < b.vid) {
    return -1;
  }
  if (a.vid > b.vid) {
    return 1;
  }
  return 0;
}

function orderRoster(roster) {
  const copies = roster.slice();
  copies.sort(compareVigilantes);
  return copies;
}

function takeTop(roster, k) {
  return orderRoster(roster).slice(0, k);
}

function topK(roster, k, minScore, maxHeat) {
  return takeTop(filterRoster(roster, minScore, maxHeat), k);
}

function renderRanked(roster, k, minScore, maxHeat) {
  const picked = topK(roster, k, minScore, maxHeat);
  const lines = ["OK LEADERBOARD count=" + picked.length];
  for (let i = 0; i < picked.length; i += 1) {
    const vig = picked[i];
    lines.push("RANK i=" + (i + 1) + " id=" + vig.vid + " score=" + vig.score +
      " captures=" + vig.captures + " heat=" + vig.heat);
  }
  return lines;
}

module.exports = { passes, filterRoster, compareVigilantes, orderRoster, takeTop, topK, renderRanked };
