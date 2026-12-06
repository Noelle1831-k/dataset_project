"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Graph } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const { formatPath } = require("./query");
const { topNodes } = require("./ranking");
const { statsLine } = require("./analytics");

function handle(graph, history, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "NODE") {
    return mutations.createNode(graph, history, args);
  }
  if (cmd === "EDGE") {
    return mutations.createEdge(graph, history, args);
  }
  if (cmd === "DELNODE") {
    return mutations.deleteNode(graph, history, args);
  }
  if (cmd === "DELEDGE") {
    return mutations.deleteEdge(graph, history, args);
  }
  if (cmd === "PATH") {
    if (args.length !== 2) {
      return ["ERR BAD_ARG"];
    }
    if (!parser.validId(args[0]) || !parser.validId(args[1])) {
      return ["ERR BAD_ARG"];
    }
    return formatPath(graph, args[0], args[1]);
  }
  if (cmd === "TOP") {
    if (args.length !== 1) {
      return ["ERR BAD_ARG"];
    }
    const limit = parser.parseInteger(args[0]);
    if (limit === null) {
      return ["ERR BAD_ARG"];
    }
    return topNodes(graph, limit);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR BAD_ARG"];
    }
    return [statsLine(graph)];
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR BAD_ARG"];
    }
    return [history.undo(graph)];
  }
  return ["ERR UNKNOWN_CMD"];
}

function runStream(lines, emit) {
  const graph = new Graph();
  const history = new History();
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const out = handle(graph, history, tokens);
    for (let j = 0; j < out.length; j += 1) {
      emit(out[j]);
    }
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  runStream(data.split("\n"), function (text) {
    console.log(text);
  });
}

main();

module.exports = { handle, runStream };
