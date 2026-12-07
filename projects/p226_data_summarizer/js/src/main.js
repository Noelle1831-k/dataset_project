"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const QUIT_SIGNAL = "__QUIT__";

function dispatch(store, history, tokens) {
  const command = parser.commandOf(tokens);
  if (command === "") {
    return null;
  }
  switch (command) {
    case "QUIT":
      if (tokens.length !== 1) {
        return "ERR SYNTAX";
      }
      return QUIT_SIGNAL;
    case "CREATE":
      return mutations.doCreate(store, tokens);
    case "ADD":
      return mutations.doAdd(store, tokens, history);
    case "UPDATE":
      return mutations.doUpdate(store, tokens, history);
    case "DEL":
      return mutations.doDelete(store, tokens, history);
    case "UNDO":
      return historyModule.doUndo(store, tokens, history);
    case "LIST":
      return query.doList(store, tokens);
    case "RANK":
      return ranking.doRank(store, tokens);
    case "SUMMARY":
      return analytics.doSummary(store, tokens);
    case "GROUPS":
      return analytics.doGroups(store, tokens);
    default:
      return "ERR SYNTAX";
  }
}

function runStream(text) {
  const store = new storeModule.Store();
  const history = new historyModule.History();
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const output = dispatch(store, history, parser.tokenize(lines[index]));
    if (output === QUIT_SIGNAL) {
      break;
    }
    if (output) {
      console.log(output);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  process.exitCode = runStream(text);
}

main();
