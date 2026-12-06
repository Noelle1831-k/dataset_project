"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const { ParseError, splitLine, requireCount } = require("./parser");
const { Store } = require("./store");

function execute(store, history, tokens, output) {
  const command = tokens[0].toUpperCase();
  if (command === "ADD") {
    output.push(...mutations.addBook(store, history, tokens));
  } else if (command === "LOG") {
    output.push(...mutations.logProgress(store, history, tokens));
  } else if (command === "EDIT") {
    output.push(...mutations.editBook(store, history, tokens));
  } else if (command === "DEL") {
    output.push(...mutations.deleteBook(store, history, tokens));
  } else if (command === "LIST") {
    output.push(...query.runList(store, tokens));
  } else if (command === "STATS") {
    output.push(...analytics.runStats(store, history, tokens));
  } else if (command === "UNDO") {
    requireCount(tokens, 1);
    output.push(...historyModule.undo(store, history));
  } else {
    throw new ParseError("ERR SYNTAX");
  }
}

function main() {
  const store = new Store();
  const history = new historyModule.History();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens.length === 1 && tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = [];
    try {
      execute(store, history, tokens, output);
    } catch (error) {
      if (error instanceof ParseError) {
        output.push(`ERR ${error.code.replace("ERR ", "")}`);
      } else {
        output.push("ERR SYNTAX");
      }
    }
    for (const line of output) {
      console.log(line);
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}
