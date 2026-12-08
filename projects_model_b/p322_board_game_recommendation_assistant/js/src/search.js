"use strict";

const MAX_SCORE = 10000;

function createSearch() {
  function eligible(game, pref) {
    return game.min_players <= pref.players && pref.players <= game.max_players && game.minutes <= pref.minutes;
  }

  function themeAffinity(game, pref) {
    if (pref.themes.length === 0) return 1000;
    const hits = pref.themes.filter((theme) => game.themes.includes(theme)).length;
    return Math.min(1500, 500 * hits);
  }

  function score(game, pref) {
    const durationFit = Math.floor((2500 * Math.min(pref.minutes, game.minutes)) / Math.max(pref.minutes, game.minutes));
    const complexityFit = 2000 - 300 * Math.abs(game.complexity - pref.complexity);
    const themeFit = themeAffinity(game, pref);
    return Math.min(MAX_SCORE, 2000 + durationFit + complexityFit + themeFit + 20 * game.rating);
  }

  function matching(games, pref) {
    return games.filter((game) => eligible(game, pref));
  }

  function compareText(left, right) {
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
  }

  function rank(games, pref, top) {
    const scored = matching(games, pref).map((game) => ({ game, score: score(game, pref) }));
    scored.sort((left, right) => (right.score - left.score) || (right.game.rating - left.game.rating)
      || compareText(left.game.name, right.game.name) || compareText(left.game.id, right.game.id));
    return scored.slice(0, top);
  }

  return { eligible, themeAffinity, score, matching, rank };
}

module.exports = { MAX_SCORE, createSearch };
