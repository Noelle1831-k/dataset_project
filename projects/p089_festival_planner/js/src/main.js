"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handle(state, hist, tokens) {
  const parsed = parser.parseCommand(tokens);
  const command = parsed.command;
  const args = parsed.args;
  if (command === "INIT") {
    if (args.length !== 1) {
      return ["ERR E_ARGS"];
    }
    const budget = parser.parseInteger(args[0]);
    if (budget === null || budget < 0 || budget > mutations.MAX_BUDGET) {
      return ["ERR E_ARGS"];
    }
    state.reset(budget);
    hist.clear();
    return ["OK init budget=" + budget];
  }
  if (command === "BOOK") {
    if (args.length !== 5) {
      return ["ERR E_ARGS"];
    }
    if (!parser.validId(args[0]) || !parser.validGenre(args[1])) {
      return ["ERR E_ARGS"];
    }
    const fee = parser.parseInteger(args[2]);
    const draw = parser.parseInteger(args[3]);
    const slot = parser.parseInteger(args[4]);
    return [mutations.book(state, hist, args[0], args[1], fee, draw, slot)];
  }
  if (command === "CANCEL") {
    if (args.length !== 1 || !parser.validId(args[0])) {
      return ["ERR E_ARGS"];
    }
    return [mutations.cancel(state, hist, args[0])];
  }
  if (command === "PRICE") {
    if (args.length !== 1) {
      return ["ERR E_ARGS"];
    }
    return [mutations.setPrice(state, hist, parser.parseInteger(args[0]))];
  }
  if (command === "STEP") {
    if (args.length !== 1) {
      return ["ERR E_ARGS"];
    }
    return mutations.step(state, hist, parser.parseInteger(args[0]), analytics.formatDay);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR E_ARGS"];
    }
    return [hist.undo(state)];
  }
  if (command === "LIST") {
    if (args.length === 0) {
      return query.listLines(state, null);
    }
    if (args.length === 1 && parser.validGenre(args[0])) {
      return query.listLines(state, args[0]);
    }
    return ["ERR E_ARGS"];
  }
  if (command === "TOP") {
    if (args.length !== 1) {
      return ["ERR E_ARGS"];
    }
    const limit = parser.parseInteger(args[0]);
    if (limit === null || limit < 1 || limit > store.SLOT_COUNT) {
      return ["ERR E_ARGS"];
    }
    return ranking.topLines(state, limit);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return ["ERR E_ARGS"];
    }
    return analytics.statsLines(state);
  }
  if (command === "STATE") {
    if (args.length !== 0) {
      return ["ERR E_ARGS"];
    }
    return [query.stateLine(state)];
  }
  return ["ERR E_CMD"];
}

function runSession(text) {
  const state = new store.Festival();
  const hist = new historyModule.History();
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const tokens = parser.tokenize(lines[index]);
    index += 1;
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      process.stdout.write("ERR E_ARGS\n");
      continue;
    }
    const outputs = handle(state, hist, tokens);
    process.stdout.write(outputs.join("\n") + "\n");
  }
  return 0;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  return runSession(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handle, runSession, main };
