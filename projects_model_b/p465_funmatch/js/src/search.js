"use strict";

const { allowOnly, parseUint, protocolError, requireField } = require("./lexer");
const { validateDifficulty, validateTheme } = require("./domain");
const metrics = require("./metrics");

function compareNames(left, right) {
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function matchesFilters(player, theme, difficulty, minScore) {
  if (theme !== null && player.theme !== theme) {
    return false;
  }
  if (difficulty !== null && player.difficulty !== difficulty) {
    return false;
  }
  return player.bestScore >= minScore;
}

function sortForFilter(players) {
  return players.slice().sort((left, right) => {
    if (left.bestScore !== right.bestScore) {
      return right.bestScore - left.bestScore;
    }
    return compareNames(left, right);
  });
}

function rankForBoard(players, minGames) {
  const eligible = players.filter((player) => player.games >= minGames);
  return eligible.sort((left, right) => {
    if (left.bestScore !== right.bestScore) {
      return right.bestScore - left.bestScore;
    }
    if (left.games !== right.games) {
      return right.games - left.games;
    }
    return compareNames(left, right);
  });
}

function createSearchService(repository) {
  function handleFilter(fields) {
    allowOnly(fields, ["theme", "difficulty", "min_score"]);
    const theme = "theme" in fields ? validateTheme(fields.theme) : null;
    const difficulty = "difficulty" in fields
      ? validateDifficulty(fields.difficulty) : null;
    const minScore = "min_score" in fields ? parseUint(fields.min_score) : 0;
    const selected = repository.allPlayers().filter((player) =>
      matchesFilters(player, theme, difficulty, minScore));
    return metrics.renderFilter(sortForFilter(selected));
  }

  function handleLeaderboard(fields) {
    allowOnly(fields, ["top", "theme", "difficulty", "min_games"]);
    if (!("top" in fields)) {
      throw protocolError("ARG");
    }
    const top = parseUint(fields.top);
    if (top < 1 || top > 10) {
      throw protocolError("TOP");
    }
    const theme = "theme" in fields ? validateTheme(fields.theme) : null;
    const difficulty = "difficulty" in fields
      ? validateDifficulty(fields.difficulty) : null;
    const minGames = "min_games" in fields ? parseUint(fields.min_games) : 0;
    const selected = repository.allPlayers().filter((player) =>
      (theme === null || player.theme === theme) &&
      (difficulty === null || player.difficulty === difficulty));
    return metrics.renderLeaderboard(rankForBoard(selected, minGames).slice(0, top));
  }

  return { handleFilter, handleLeaderboard };
}

module.exports = { createSearchService, matchesFilters, rankForBoard, sortForFilter };
