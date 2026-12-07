"use strict";

const fs = require("fs");
const { Journal } = require("./history");
const { addFlow, deleteFlow, updateFlow } = require("./mutations");
const { tokenize } = require("./parser");
const { filterFlows, showFlow } = require("./query");
const { topFlows } = require("./ranking");
const { statReport } = require("./analytics");
const { Store } = require("./store");

function dispatch(store, journal, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    const result = addFlow(store, journal, tokens);
    if (result.code !== null) {
      return [result.code];
    }
    return ["OK ADD " + result.id + " " + result.score];
  }
  if (cmd === "UPD") {
    const result = updateFlow(store, journal, tokens);
    if (result.code !== null) {
      return [result.code];
    }
    return ["OK UPD " + result.id + " " + result.score];
  }
  if (cmd === "DEL") {
    const result = deleteFlow(store, journal, tokens);
    if (result.code !== null) {
      return [result.code];
    }
    return ["OK DEL " + result.id];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const result = journal.undo(store);
    if (result.code !== null) {
      return [result.code];
    }
    return ["OK UNDO " + result.op + " " + result.id + " " + result.score];
  }
  if (cmd === "SHOW") {
    return showFlow(store, tokens);
  }
  if (cmd === "TOP") {
    return topFlows(store, tokens);
  }
  if (cmd === "Q") {
    return filterFlows(store, tokens);
  }
  if (cmd === "STAT") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return [statReport(store)];
  }
  return ["ERR SYNTAX"];
}

function run(lines, out) {
  const store = new Store();
  const journal = new Journal();
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = dispatch(store, journal, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text.split("\n"), []);
  for (let i = 0; i < output.length; i += 1) {
    process.stdout.write(output[i] + "\n");
  }
  return 0;
}

process.exit(main());
