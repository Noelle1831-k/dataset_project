"use strict";

const fs = require("fs");
const P = require("./parser");
const S = require("./store");
const M = require("./mutations");
const H = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function successLine(tokens, code) {
  if (code !== "OK") {
    return "ERR " + code;
  }
  if (tokens[0] === "SHELF") {
    return "OK SHELF " + tokens[1];
  }
  return "OK " + tokens[0] + " " + tokens[1];
}

function mutate(store, history, command, tokens) {
  if (command === "SHELF") {
    return M.createShelf(store, history, tokens);
  }
  if (command === "ADD") {
    return M.addBook(store, history, tokens);
  }
  if (command === "UPDATE") {
    return M.updateBook(store, history, tokens);
  }
  return M.removeBook(store, history, tokens);
}

function handle(store, history, line) {
  const tokens = P.splitWords(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  if (command === "QUIT") {
    return null;
  }
  if (["SHELF", "ADD", "UPDATE", "REMOVE"].includes(command)) {
    const code = mutate(store, history, command, tokens);
    return [successLine(tokens, code)];
  }
  if (command === "SEARCH") {
    if (tokens.length !== 4) {
      return ["ERR ARG"];
    }
    const scope = tokens[1];
    if (scope !== "*" && !P.validName(scope)) {
      return ["ERR ARG"];
    }
    if (scope !== "*" && store.findShelf(scope) === null) {
      return ["ERR SHELF"];
    }
    const low = P.parseUint(tokens[2], 0, 100);
    if (low === null) {
      return ["ERR RATING"];
    }
    const high = P.parseUint(tokens[3], 0, 10000);
    if (high === null) {
      return ["ERR PAGES"];
    }
    return query.render(query.collect(store, scope, low, high));
  }
  if (command === "REPORT") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const scope = tokens[1];
    if (scope !== "*" && !P.validName(scope)) {
      return ["ERR ARG"];
    }
    if (scope !== "*" && store.findShelf(scope) === null) {
      return ["ERR SHELF"];
    }
    return [analytics.report(store, scope)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return history.undo(store) ? ["OK UNDO"] : ["ERR HISTORY"];
  }
  return ["ERR UNKNOWN"];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const store = new S.Store();
  const history = new H.History();
  const output = [];
  for (const line of lines) {
    const result = handle(store, history, line);
    if (result === null) {
      break;
    }
    for (const row of result) {
      output.push(row);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
