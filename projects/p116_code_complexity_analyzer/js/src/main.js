"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const EXIT_WORDS = ["QUIT", "EXIT"];

function dispatch(tokens, registry, undoStack) {
  const command = tokens[0];
  if (command === "ADD") {
    return mutations.addSnippet(registry, undoStack, tokens);
  }
  if (command === "UPDATE") {
    return mutations.updateSnippet(registry, undoStack, tokens);
  }
  if (command === "DEL") {
    return mutations.deleteSnippet(registry, undoStack, tokens);
  }
  if (command === "COMPUTE") {
    return mutations.computeSnippet(registry, tokens);
  }
  if (command === "TOP") {
    return ranking.runTop(registry, tokens);
  }
  if (command === "QUERY") {
    return query.runQuery(registry, tokens);
  }
  if (command === "STATS") {
    return analytics.runStats(registry, tokens);
  }
  if (command === "UNDO") {
    if (!parser.needArgs(tokens, 1)) {
      return ["ERR BAD_ARGS"];
    }
    return [history.undoLast(registry, undoStack)];
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const registry = store.newStore();
  const undoStack = new history.History();
  const output = [];
  let index = 0;
  while (index < lines.length) {
    const tokens = parser.tokenize(lines[index]);
    index += 1;
    if (tokens.length === 0) {
      continue;
    }
    if (EXIT_WORDS.indexOf(tokens[0]) >= 0) {
      break;
    }
    const responses = dispatch(tokens, registry, undoStack);
    for (let pos = 0; pos < responses.length; pos += 1) {
      output.push(responses[pos]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exit(main());
