"use strict";

const fs = require("fs");
const parser = require("./parser");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const { Store } = require("./store");

function run() {
  let empire = new Store();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = parser.splitTokens(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "INIT") {
      if (tokens.length !== 3) {
        console.log("ERR SYNTAX");
        continue;
      }
      const gold = parser.parseNonneg(tokens[1]);
      const food = parser.parseNonneg(tokens[2]);
      if (gold === null || food === null || gold > 1000000000 || food > 1000000000) {
        console.log("ERR ARG");
        continue;
      }
      empire = new Store(gold, food);
      console.log("OK INIT", gold, food, 0);
    } else if (command === "ADD") {
      mutations.add(empire, tokens);
    } else if (command === "TRAIN") {
      mutations.train(empire, tokens);
    } else if (command === "ATTACK") {
      mutations.attack(empire, tokens);
    } else if (command === "RAZE") {
      mutations.raze(empire, tokens);
    } else if (command === "UNDO") {
      if (tokens.length !== 2) {
        console.log("ERR SYNTAX");
        continue;
      }
      const steps = parser.parseInteger(tokens[1]);
      if (steps === null || steps < 1 || steps > 1000000) {
        console.log("ERR ARG");
        continue;
      }
      const actual = history.undo(empire, steps);
      if (actual === 0) {
        console.log("ERR HISTORY");
      } else {
        console.log("OK UNDO", actual, history.size(empire));
      }
    } else if (command === "QUERY") {
      query.query(empire, tokens);
    } else if (command === "RANK") {
      ranking.rank(empire, tokens);
    } else if (command === "STATS") {
      analytics.stats(empire, tokens);
    } else if (command === "QUIT") {
      if (tokens.length !== 1) {
        console.log("ERR SYNTAX");
        continue;
      }
      break;
    } else {
      console.log("ERR COMMAND");
    }
  }
}

run();
