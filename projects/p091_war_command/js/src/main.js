"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function newGame() {
  return { state: store.emptyState(), undo: [] };
}

function handle(game, tokens) {
  const command = tokens[0];
  const count = tokens.length;
  if (command === "INIT") {
    if (count !== 3) {
      return [parser.error("BAD_SYNTAX")];
    }
    const gold = parser.parseNonNegative(tokens[1]);
    const cap = parser.parseNonNegative(tokens[2]);
    if (gold === null || cap === null) {
      return [parser.error("BAD_INT")];
    }
    return mutations.init(game, gold, cap);
  }
  if (command === "RECRUIT") {
    if (count !== 4) {
      return [parser.error("BAD_SYNTAX")];
    }
    return mutations.recruit(game, tokens[1], tokens[2], tokens[3]);
  }
  if (command === "DEPLOY") {
    if (count !== 3) {
      return [parser.error("BAD_SYNTAX")];
    }
    return mutations.deploy(game, tokens[1], tokens[2]);
  }
  if (command === "ATTACK") {
    if (count !== 3) {
      return [parser.error("BAD_SYNTAX")];
    }
    return mutations.attack(game, tokens[1], tokens[2]);
  }
  if (command === "DISBAND") {
    if (count !== 2) {
      return [parser.error("BAD_SYNTAX")];
    }
    return mutations.disband(game, tokens[1]);
  }
  if (command === "UNDO") {
    if (count !== 1) {
      return [parser.error("BAD_SYNTAX")];
    }
    return history.undo(game);
  }
  if (command === "RANK") {
    if (count !== 2 && count !== 3) {
      return [parser.error("BAD_SYNTAX")];
    }
    const limit = parser.parseNonNegative(tokens[1]);
    if (limit === null) {
      return [parser.error("BAD_INT")];
    }
    if (limit === 0) {
      return [parser.error("BAD_K")];
    }
    const terrName = count === 3 ? tokens[2] : null;
    return ranking.rank(game.state, limit, terrName);
  }
  if (command === "STATS") {
    if (count !== 1) {
      return [parser.error("BAD_SYNTAX")];
    }
    return analytics.stats(game.state);
  }
  return [parser.error("UNKNOWN_CMD")];
}

function run(text) {
  const game = newGame();
  const output = [];
  const rows = text.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = parser.tokenize(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length > 1) {
        output.push(parser.error("BAD_SYNTAX"));
        continue;
      }
      break;
    }
    const lines = handle(game, tokens);
    for (let j = 0; j < lines.length; j += 1) {
      output.push(lines[j]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();
