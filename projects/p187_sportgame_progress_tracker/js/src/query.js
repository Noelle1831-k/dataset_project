"use strict";

function filterBySport(tracker, sport) {
  const out = [];
  for (const entry of tracker.scan()) {
    if (entry.sport === sport) {
      out.push(entry);
    }
  }
  return out;
}

function filterByGame(tracker, sport, game) {
  const out = [];
  for (const entry of tracker.scan()) {
    if (entry.sport !== sport) {
      continue;
    }
    if (entry.game !== game) {
      continue;
    }
    out.push(entry);
  }
  return out;
}

function filterByScore(tracker, sport, floorScore) {
  const out = [];
  for (const entry of tracker.scan()) {
    if (entry.sport === sport && entry.score >= floorScore) {
      out.push(entry);
    }
  }
  return out;
}

function selectGame(tracker, sport, game) {
  if (game === null || game === undefined) {
    return filterBySport(tracker, sport);
  }
  return filterByGame(tracker, sport, game);
}

function countBySport(tracker, sport) {
  return filterBySport(tracker, sport).length;
}

function distinctGames(tracker, sport) {
  const games = {};
  for (const entry of tracker.scan()) {
    if (entry.sport === sport) {
      games[entry.game] = true;
    }
  }
  return Object.keys(games).sort();
}

module.exports = {
  filterBySport,
  filterByGame,
  filterByScore,
  selectGame,
  countBySport,
  distinctGames,
};
