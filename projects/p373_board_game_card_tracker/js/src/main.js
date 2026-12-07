"use strict";

const fs = require("fs");
const { CliError, parseCondition, parseIdent, parseInteger, parseRank,
  parseSearch, parseTags, parseUpdate, words } = require("./parser");
const { newState } = require("./store");
const { addCard, removeCard, updateCard } = require("./mutations");
const { undoLast } = require("./history");
const { formatCard, searchCards } = require("./query");
const { metricFor, rankCards } = require("./ranking");
const { computeStats, formatStats } = require("./analytics");

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    if (tokens.length !== 7) {
      throw new CliError("SYNTAX");
    }
    const id = parseInteger(tokens[1], 1, 9999);
    const name = parseIdent(tokens[2], 1, 18);
    const qty = parseInteger(tokens[3], 1, 99);
    const cond = parseCondition(tokens[4]);
    const folder = parseIdent(tokens[5], 1, 12);
    const tags = parseTags(tokens[6]);
    return ["OK ADD " + id + " " + addCard(state, id, name, qty, cond, folder, tags)];
  }
  if (command === "UPDATE") {
    const parsed = parseUpdate(tokens.slice(1));
    updateCard(state, parsed.id, parsed.field, parsed.value);
    return ["OK UPDATE " + parsed.id];
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2) {
      throw new CliError("SYNTAX");
    }
    const id = parseInteger(tokens[1], 1, 9999);
    removeCard(state, id);
    return ["OK REMOVE " + id];
  }
  if (command === "SEARCH") {
    const parsed = parseSearch(tokens.slice(1));
    const cards = searchCards(state, parsed.folder, parsed.tag, parsed.minimum, parsed.minQty);
    return ["RESULT " + cards.length].concat(cards.map(formatCard));
  }
  if (command === "RANK") {
    const parsed = parseRank(tokens.slice(1));
    const cards = rankCards(state, parsed.count, parsed.key);
    const rows = ["RANK " + cards.length];
    cards.forEach((card, index) => {
      rows.push((index + 1) + " " + card.id + " " + card.name + " " + metricFor(card, parsed.key));
    });
    return rows;
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      throw new CliError("SYNTAX");
    }
    return formatStats(computeStats(state));
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      throw new CliError("SYNTAX");
    }
    const result = undoLast(state);
    if (!result) {
      throw new CliError("EMPTY");
    }
    return ["UNDO " + result.kind + " " + result.id];
  }
  throw new CliError("SYNTAX");
}

function run(text) {
  const state = newState();
  for (const line of text.split(/\r?\n/)) {
    const tokens = words(line);
    if (!tokens.length) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT" && tokens.length === 1) {
      break;
    }
    let rows;
    try {
      rows = dispatch(state, tokens);
    } catch (error) {
      const code = error instanceof CliError ? error.code : "SYNTAX";
      rows = ["ERR " + code];
    }
    for (const row of rows) {
      console.log(row);
    }
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
}

main();
