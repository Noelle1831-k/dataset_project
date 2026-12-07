"use strict";

const { isSport } = require("./domain");
const metrics = require("./metrics");

class SearchError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function resolveSport(token) {
  // The '*' wildcard bypasses the sport predicate entirely.
  const word = String(token).toUpperCase();
  if (word === "*") {
    return word;
  }
  if (!isSport(word)) {
    throw new SearchError("SPORT");
  }
  return word;
}

function scoreOf(athlete) {
  return metrics.techniqueScore(athlete);
}

function passes(athlete, sport, minScore) {
  if (sport !== "*" && athlete.sport !== sport) {
    return false;
  }
  return scoreOf(athlete) >= minScore;
}

function sortKey(athlete) {
  // Multi-key ordering: descending score first, identifier ascending second.
  return [-scoreOf(athlete), athlete.aid];
}

function compareAthletes(left, right) {
  const leftKey = sortKey(left);
  const rightKey = sortKey(right);
  if (leftKey[0] !== rightKey[0]) {
    return leftKey[0] - rightKey[0];
  }
  return leftKey[1] < rightKey[1] ? -1 : 1;
}

function filterAthletes(repo, sport, minScore) {
  return repo.allAthletes()
    .filter((athlete) => passes(athlete, sport, minScore))
    .sort(compareAthletes);
}

function leaderboard(repo, limit) {
  const ranked = repo.allAthletes()
    .filter((athlete) => athlete.samples.length > 0)
    .sort(compareAthletes);
  return ranked.slice(0, limit);
}

function renderFilter(repo, sport, minScore) {
  const matches = filterAthletes(repo, sport, minScore);
  const lines = [`OK FILTER count=${matches.length}`];
  for (let i = 0; i < matches.length; i += 1) {
    lines.push(metrics.renderRow(matches[i].aid, metrics.evaluateMetrics(matches[i])));
  }
  return lines;
}

function renderLeaderboard(repo, limit) {
  const ranked = leaderboard(repo, limit);
  const lines = [`OK LEADERBOARD k=${limit} count=${ranked.length}`];
  let position = 1;
  for (let i = 0; i < ranked.length; i += 1) {
    lines.push(metrics.renderRank(position, ranked[i].aid, scoreOf(ranked[i])));
    position += 1;
  }
  return lines;
}

module.exports = { SearchError, resolveSport, scoreOf, passes, sortKey, compareAthletes, filterAthletes, leaderboard, renderFilter, renderLeaderboard };
