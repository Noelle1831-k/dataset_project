"use strict";

function evaluateStats(games) {
  const count = games.length;
  if (count === 0) {
    return { total: 0, theme_count: 0, avg_min_players: 0, avg_max_players: 0, avg_minutes: 0,
      median_minutes: 0, avg_complexity_x100: 0, avg_rating_x100: 0, max_complexity: 0 };
  }
  const ordered = games.map((game) => game.minutes).sort((left, right) => left - right);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 0 ? Math.floor((ordered[middle - 1] + ordered[middle]) / 2) : ordered[middle];
  const themes = new Set();
  let minPlayers = 0;
  let maxPlayers = 0;
  let minutes = 0;
  let complexity = 0;
  let rating = 0;
  for (const game of games) {
    minPlayers += game.min_players;
    maxPlayers += game.max_players;
    minutes += game.minutes;
    complexity += game.complexity;
    rating += game.rating;
    game.themes.forEach((theme) => themes.add(theme));
  }
  return {
    total: count,
    theme_count: themes.size,
    avg_min_players: Math.floor(minPlayers / count),
    avg_max_players: Math.floor(maxPlayers / count),
    avg_minutes: Math.floor(minutes / count),
    median_minutes: median,
    avg_complexity_x100: Math.floor((complexity * 100) / count),
    avg_rating_x100: Math.floor((rating * 100) / count),
    max_complexity: Math.max(...games.map((game) => game.complexity)),
  };
}

function renderStats(stats) {
  const keys = ["total", "theme_count", "avg_min_players", "avg_max_players", "avg_minutes",
    "median_minutes", "avg_complexity_x100", "avg_rating_x100", "max_complexity"];
  return `OK STATS ${keys.map((key) => `${key}=${stats[key]}`).join(" ")}`;
}

function renderThemes(themes) {
  return themes.length === 0 ? "-" : themes.join(",");
}

function renderPref(pref) {
  return `OK PREF players=${pref.players} minutes=${pref.minutes} complexity=${pref.complexity} themes=${renderThemes(pref.themes)} top=${pref.top}`;
}

function renderGame(rank, game, score) {
  return `GAME rank=${rank} id=${game.id} name=${game.name} score=${score} players=${game.min_players}-${game.max_players} minutes=${game.minutes} complexity=${game.complexity} themes=${renderThemes(game.themes)} rating=${game.rating}`;
}

module.exports = { evaluateStats, renderStats, renderThemes, renderPref, renderGame };
