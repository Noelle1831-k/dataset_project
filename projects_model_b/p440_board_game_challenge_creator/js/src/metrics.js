"use strict";

const domain = require("./domain");

// Integer scoring, policy alerts and floor statistical formatters.
function scoreOf(challenge) {
  const need = challenge.players * 50;
  let fit;
  if (challenge.resources >= need) {
    fit = 50;
  } else {
    fit = Math.floor((challenge.resources * 50) / need);
  }
  const balance = 40 - Math.abs(challenge.players - 4) * 10;
  const mission = Math.min(domain.missionTargets(challenge), 300);
  return 100 + balance + challenge.difficulty * 25 + mission + fit;
}

function tierOf(score) {
  if (score >= 480) {
    return "ELITE";
  }
  if (score >= 380) {
    return "STRONG";
  }
  if (score >= 280) {
    return "BALANCED";
  }
  if (score >= 180) {
    return "FRAGILE";
  }
  return "BROKEN";
}

function alertsOf(challenge) {
  const need = challenge.players * 50;
  const alerts = [];
  if (challenge.players === 6 && challenge.resources < 300) {
    alerts.push("OVERCROWDED");
  }
  if (challenge.difficulty === 5 && challenge.players <= 2) {
    alerts.push("BRUTAL");
  }
  if (challenge.resources < need && domain.missionCount(challenge) >= 3) {
    alerts.push("STARVED");
  }
  if (challenge.difficulty <= 1 && domain.missionTargets(challenge) < 20) {
    alerts.push("TRIVIAL");
  }
  return alerts.length ? alerts.join(",") : "NONE";
}

function meanOf(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentileOf(values, percent) {
  const ordered = values.slice().sort((a, b) => a - b);
  let index = Math.floor(((ordered.length - 1) * percent) / 100);
  if (index < 0) {
    index = 0;
  }
  return ordered[index];
}

function renderRow(challenge, score) {
  return "ROW id=" + challenge.cid + " board=" + challenge.board +
    " players=" + challenge.players + " difficulty=" + challenge.difficulty +
    " resources=" + challenge.resources + " missions=" + domain.missionCount(challenge) +
    " targets=" + domain.missionTargets(challenge) + " score=" + score +
    " tier=" + tierOf(score);
}

function renderSummary(scores) {
  if (scores.length === 0) {
    return "SUMMARY mean=0 median=0 max=0 p90=0";
  }
  let top = scores[0];
  for (const value of scores) {
    if (value > top) {
      top = value;
    }
  }
  return "SUMMARY mean=" + meanOf(scores) + " median=" + medianOf(scores) +
    " max=" + top + " p90=" + percentileOf(scores, 90);
}

module.exports = {
  scoreOf,
  tierOf,
  alertsOf,
  meanOf,
  medianOf,
  percentileOf,
  renderRow,
  renderSummary,
};
