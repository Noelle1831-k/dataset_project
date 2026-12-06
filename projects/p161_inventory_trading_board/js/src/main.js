"use strict";

const fs = require("fs");
const { bounded, tokenize } = require("./parser");
const { Board } = require("./store");
const { History } = require("./history");
const { searchListings } = require("./query");
const { rankSellers } = require("./ranking");
const { statsReport } = require("./analytics");
const {
  addListing, updateListing, deleteListing, buyListing, ratePlayer,
} = require("./mutations");

function dispatch(board, history, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "INIT") {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    const gold = bounded(args[0], 0, 1000000000);
    if (gold === null) {
      return "ERR ARG";
    }
    board.reset(gold);
    history.clear();
    return `OK INIT ${gold}`;
  }
  if (command === "ADD") {
    return addListing(board, history, args);
  }
  if (command === "UPDATE") {
    return updateListing(board, history, args);
  }
  if (command === "DEL") {
    return deleteListing(board, history, args);
  }
  if (command === "BUY") {
    return buyListing(board, history, args);
  }
  if (command === "RATE") {
    return ratePlayer(board, history, args);
  }
  if (command === "SEARCH") {
    return searchListings(board, args);
  }
  if (command === "RANK") {
    return rankSellers(board, args);
  }
  if (command === "STATS") {
    return statsReport(board, args);
  }
  if (command === "UNDO") {
    return history.undo(board, args);
  }
  return "ERR COMMAND";
}

function main() {
  const board = new Board();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const response = dispatch(board, history, tokens);
    console.log(response);
  }
}

main();
