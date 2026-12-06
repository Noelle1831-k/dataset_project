"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(st, tokens) {
  const command = tokens[0];
  if (command === "QUIT") {
    return null;
  }
  const mutation = mutations.dispatchMutation(st, tokens);
  if (mutation !== null) {
    return mutation;
  }
  if (command === "LIST") {
    return query.handleList(st, tokens);
  }
  if (command === "RANK") {
    return ranking.handleRank(st, tokens);
  }
  if (command === "STATS") {
    return analytics.handleStats(st, tokens);
  }
  return "ERR CMD";
}

function runStream(st, lines, emit) {
  for (let i = 0; i < lines.length; i += 1) {
    let line = lines[i];
    if (line.endsWith("\r")) {
      line = line.slice(0, line.length - 1);
    }
    if (line.trim() === "") {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = dispatch(st, tokens);
    if (result !== null && result !== undefined && result.length > 0) {
      emit(result);
    }
  }
  return st;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const st = new store.Store();
  const out = [];
  runStream(st, parser.splitLines(text), (line) => out.push(line));
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
