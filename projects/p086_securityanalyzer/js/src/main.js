"use strict";

const fs = require("fs");

const { auditSummary } = require("./analytics");
const { UndoStack } = require("./history");
const { cmdAsset, cmdPatch, cmdVuln } = require("./mutations");
const { parseBounded, tokenize } = require("./parser");
const { listFindings } = require("./query");
const { rankAssets } = require("./ranking");
const { Store } = require("./store");

function dispatch(store, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "ASSET") {
    return [cmdAsset(store, hist, args)];
  }
  if (cmd === "VULN") {
    return [cmdVuln(store, hist, args)];
  }
  if (cmd === "PATCH") {
    return [cmdPatch(store, hist, args)];
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [hist.undo(store)];
  }
  if (cmd === "LIST") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const minSev = parseBounded(args[0], 0, 4);
    if (minSev === null) {
      return ["ERR ARG"];
    }
    return listFindings(store, minSev);
  }
  if (cmd === "RANK") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const k = parseBounded(args[0], 1, 1000000);
    if (k === null) {
      return ["ERR ARG"];
    }
    return rankAssets(store, k);
  }
  if (cmd === "AUDIT") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return [auditSummary(store)];
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const store = new Store();
  const hist = new UndoStack();
  const lines = [];
  const records = text.split("\n");
  for (let i = 0; i < records.length; i += 1) {
    const tokens = tokenize(records[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = dispatch(store, hist, tokens);
    for (const line of out) {
      lines.push(line);
    }
  }
  return lines;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
}

main();
