"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const games = new Map();

  function total() {
    return games.size;
  }

  function contains(id) {
    return games.has(id);
  }

  function add(game) {
    if (games.has(game.id)) throw new DomainError("EXISTS", game.id);
    games.set(game.id, game);
  }

  function get(id) {
    if (!games.has(id)) throw new DomainError("NOT_FOUND", id);
    return games.get(id);
  }

  function replace(game) {
    if (!games.has(game.id)) throw new DomainError("NOT_FOUND", game.id);
    games.set(game.id, game);
  }

  function remove(id) {
    const game = get(id);
    games.delete(id);
    return game;
  }

  function all() {
    return Array.from(games.values()).sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  }

  function restore(list) {
    games.clear();
    for (const game of list) games.set(game.id, game);
  }

  function themeCount() {
    const themes = new Set();
    for (const game of games.values()) game.themes.forEach((theme) => themes.add(theme));
    return themes.size;
  }

  function maxComplexity() {
    if (games.size === 0) return 0;
    return Math.max(...Array.from(games.values()).map((game) => game.complexity));
  }

  return { total, contains, add, get, replace, remove, all, restore, themeCount, maxComplexity };
}

module.exports = { createRegistry };
