"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { tokenize } = require("./parser");
const { Game } = require("./store");

function handle(game, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    return mutations.init(game, args);
  }
  if (cmd === "CLAIM") {
    return mutations.claim(game, args);
  }
  if (cmd === "MOVE") {
    return mutations.move(game, args);
  }
  if (cmd === "TICK") {
    return mutations.tick(game, args);
  }
  if (cmd === "UNDO") {
    return mutations.undo(game, args);
  }
  if (cmd === "QUERY") {
    return query.query(game, args);
  }
  if (cmd === "RANK") {
    return ranking.rank(game, args);
  }
  if (cmd === "STATS") {
    return analytics.stats(game, args);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const game = new Game();
  const lines = text.split("\n");
  const output = [];
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = handle(game, tokens);
    for (const item of result) {
      output.push(item);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

const input = fs.readFileSync(0, "utf8");
run(input);
