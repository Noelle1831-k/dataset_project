"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handleInit(tokens) {
  const error = parser.tokenError(tokens, 5);
  if (error) {
    return { text: error, game: null, stop: false };
  }
  const values = parser.parseInts(tokens, 5);
  if (values === null) {
    return { text: "ERR ARGS", game: null, stop: false };
  }
  const rows = values[0];
  const cols = values[1];
  const moves = values[2];
  const level = values[3];
  const seed = values[4];
  if (!parser.validInit(rows, cols, moves, level, seed)) {
    return { text: "ERR RANGE", game: null, stop: false };
  }
  const game = store.createGame(rows, cols, moves, level, seed);
  const text = "OK INIT rows=" + rows + " cols=" + cols +
    " moves=" + moves + " level=" + level + " target=" + game.target;
  return { text, game, stop: false };
}

function dispatch(game, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    return handleInit(tokens);
  }
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      return { text: "ERR ARGS", game, stop: false };
    }
    return { text: "BYE", game, stop: true };
  }
  if (game === null) {
    return { text: "ERR NO_STATE", game: null, stop: false };
  }
  if (command === "SWAP") {
    const error = parser.tokenError(tokens, 4);
    if (error) {
      return { text: error, game, stop: false };
    }
    const values = parser.parseInts(tokens, 4);
    if (values === null) {
      return { text: "ERR ARGS", game, stop: false };
    }
    const result = mutations.applySwap(game, values[0], values[1], values[2], values[3]);
    if (result.code !== "OK") {
      return { text: result.code, game, stop: false };
    }
    const data = result.data;
    const text = "OK SWAP gain=" + data.gain + " score=" + data.score +
      " moves=" + data.moves + " combo=" + data.combo +
      " cleared=" + data.cleared;
    return { text, game, stop: false };
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { text: "ERR ARGS", game, stop: false };
    }
    if (!history.undo(game)) {
      return { text: "ERR NO_UNDO", game, stop: false };
    }
    const text = "OK UNDO score=" + game.score + " moves=" + game.moves +
      " cleared=" + game.totalCleared;
    return { text, game, stop: false };
  }
  if (command === "CELL") {
    const error = parser.tokenError(tokens, 2);
    if (error) {
      return { text: error, game, stop: false };
    }
    const values = parser.parseInts(tokens, 2);
    if (values === null) {
      return { text: "ERR ARGS", game, stop: false };
    }
    return { text: query.cellQuery(game, values[0], values[1]), game, stop: false };
  }
  if (command === "STATE") {
    if (tokens.length !== 1) {
      return { text: "ERR ARGS", game, stop: false };
    }
    return { text: query.stateQuery(game), game, stop: false };
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return { text: "ERR ARGS", game, stop: false };
    }
    return { text: analytics.statsText(game), game, stop: false };
  }
  if (command === "RANK") {
    const error = parser.tokenError(tokens, 1);
    if (error) {
      return { text: error, game, stop: false };
    }
    const values = parser.parseInts(tokens, 1);
    if (values === null) {
      return { text: "ERR ARGS", game, stop: false };
    }
    if (!parser.validRank(values[0])) {
      return { text: "ERR RANK_K", game, stop: false };
    }
    return { text: ranking.rankQuery(game, values[0]), game, stop: false };
  }
  return { text: "ERR UNKNOWN", game, stop: false };
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  let game = null;
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(game, tokens);
    game = result.game;
    if (result.text !== "") {
      console.log(result.text);
    }
    if (result.stop) {
      break;
    }
  }
}

run();
