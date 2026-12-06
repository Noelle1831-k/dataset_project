"use strict";

const parser = require("./parser");
const store = require("./store");
const { pushHistory, restoreHistory } = require("./history");

function err(code) {
  return ["ERR " + code];
}

function handleCreate(games, args) {
  if (!parser.expectArity(args, 4, 4)) {
    return err("ARG_COUNT");
  }
  const gid = args[0];
  const theme = args[1].toLowerCase();
  const rows = parser.toInt(args[2]);
  const cols = parser.toInt(args[3]);
  if (!parser.isId(gid)) {
    return err("SYNTAX");
  }
  if (!store.themeExists(theme)) {
    return err("THEME");
  }
  if (rows === null || cols === null || !store.validateDims(rows, cols)) {
    return err("DIM");
  }
  if (store.findGame(games, gid) !== null) {
    return err("EXISTS");
  }
  const game = store.createGame(gid, theme, rows, cols);
  if (!store.addGame(games, game)) {
    return err("LIMIT");
  }
  return ["OK CREATED " + gid + " " + String(game.count)];
}

function handleFlip(games, args) {
  if (!parser.expectArity(args, 2, 2)) {
    return err("ARG_COUNT");
  }
  const gid = args[0];
  const game = store.findGame(games, gid);
  if (game === null) {
    return err("NO_GAME");
  }
  if (game.status === "won") {
    return err("STATUS");
  }
  const card = parser.parseIndex(args[1], game.count);
  if (card < 0) {
    return err("INDEX");
  }
  if (game.state[card] !== 0) {
    return err("CARD_STATE");
  }
  pushHistory(game);
  game.state[card] = 1;
  const symbol = game.cards[card];
  if (game.pending < 0) {
    game.pending = card;
    return ["OK REVEAL " + gid + " " + String(card) + " " + symbol];
  }
  const first = game.pending;
  game.pending = -1;
  game.moves += 1;
  if (game.cards[first] === symbol) {
    game.state[first] = 2;
    game.state[card] = 2;
    game.matches += 1;
    game.streak += 1;
    if (game.streak > game.best) {
      game.best = game.streak;
    }
    game.score += 100 + 25 * game.streak;
    const lines = ["OK MATCH " + gid + " " + String(card) + " " + symbol + " " + String(game.score)];
    if (game.matches === Math.floor(game.count / 2)) {
      game.status = "won";
      lines.push("OK WIN " + gid + " " + String(game.score) + " " + String(game.moves));
    }
    return lines;
  }
  game.state[first] = 0;
  game.state[card] = 0;
  game.streak = 0;
  game.score = Math.max(0, game.score - 10);
  return ["OK MISS " + gid + " " + String(card) + " " + symbol + " " + String(game.score)];
}

function handleUndo(games, args) {
  if (!parser.expectArity(args, 1, 1)) {
    return err("ARG_COUNT");
  }
  const game = store.findGame(games, args[0]);
  if (game === null) {
    return err("NO_GAME");
  }
  if (!restoreHistory(game)) {
    return err("NO_HISTORY");
  }
  return ["OK UNDO " + game.id + " " + String(game.score)];
}

function handleRemove(games, args) {
  if (!parser.expectArity(args, 1, 1)) {
    return err("ARG_COUNT");
  }
  const gid = args[0];
  if (!store.removeGame(games, gid)) {
    return err("NO_GAME");
  }
  return ["OK REMOVED " + gid];
}

module.exports = { err, handleCreate, handleFlip, handleUndo, handleRemove };
