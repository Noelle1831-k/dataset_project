"use strict";

const parser = require("./parser");
const store = require("./store");

const STATUS_VALUES = ["playing", "won", "all"];

function listKey(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.matches !== b.matches) {
    return b.matches - a.matches;
  }
  if (a.id === b.id) {
    return 0;
  }
  return a.id < b.id ? -1 : 1;
}

function keeps(game, theme, status) {
  if (theme !== "all" && game.theme !== theme) {
    return false;
  }
  if (status === "all") {
    return true;
  }
  return game.status === status;
}

function handleList(games, args) {
  if (!parser.expectArity(args, 0, 2)) {
    return ["ERR ARG_COUNT"];
  }
  let theme = "all";
  let status = "all";
  if (args.length >= 1) {
    theme = args[0].toLowerCase();
    if (theme !== "all" && !store.themeExists(theme)) {
      return ["ERR THEME"];
    }
  }
  if (args.length === 2) {
    status = args[1].toLowerCase();
    if (!STATUS_VALUES.includes(status)) {
      return ["ERR STATUS"];
    }
  }
  const selected = [];
  for (const game of store.allGames(games)) {
    if (keeps(game, theme, status)) {
      selected.push(game);
    }
  }
  selected.sort(listKey);
  const lines = ["LIST " + String(selected.length)];
  for (const game of selected) {
    lines.push(
      "G " +
        game.id +
        " " +
        game.theme +
        " " +
        String(game.score) +
        " " +
        String(game.matches) +
        " " +
        game.status
    );
  }
  return lines;
}

module.exports = { STATUS_VALUES, listKey, keeps, handleList };
