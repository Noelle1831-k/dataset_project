"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { parseKind, parseSize, tokenize, validPath } = require("./lexer");
const { renderItems, renderReport, summarize } = require("./metrics");
const { createOps } = require("./ops");
const { createRegistry } = require("./registry");
const { filterEntries, topEntries } = require("./search");

function decorate(result) {
  return result.alert ? `${result.message}\n${result.alert}` : result.message;
}

function handle(tokens, registry, ops) {
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { stop: true };
  }
  if (command === "ADD" && tokens.length === 4) {
    const size = parseSize(tokens[2]);
    const kind = parseKind(tokens[3]);
    if (!validPath(tokens[1]) || size === undefined || kind === undefined) {
      return { text: "ERR ARG" };
    }
    return { text: decorate(ops.add(tokens[1], size, kind)) };
  }
  if (command === "UPDATE" && tokens.length === 3) {
    const size = parseSize(tokens[2]);
    if (!validPath(tokens[1]) || size === undefined) {
      return { text: "ERR ARG" };
    }
    return { text: decorate(ops.update(tokens[1], size)) };
  }
  if (command === "REMOVE" && tokens.length === 2) {
    if (!validPath(tokens[1])) {
      return { text: "ERR ARG" };
    }
    return { text: ops.remove(tokens[1]).message };
  }
  if (command === "ROLLBACK" && tokens.length === 2) {
    const steps = parseSize(tokens[1]);
    if (steps === undefined) {
      return { text: "ERR ARG" };
    }
    return { text: ops.rollback(steps).message };
  }
  if (command === "FILTER" && tokens.length === 3) {
    const kind = parseKind(tokens[1]);
    const minimum = parseSize(tokens[2]);
    if (kind === undefined || minimum === undefined) {
      return { text: "ERR ARG" };
    }
    return { text: renderItems("FILTER", filterEntries(registry.entries(), kind, minimum)) };
  }
  if (command === "TOP" && tokens.length === 2) {
    const limit = parseSize(tokens[1]);
    if (limit === undefined) {
      return { text: "ERR ARG" };
    }
    return { text: renderItems("TOP", topEntries(registry.entries(), limit)) };
  }
  if (command === "REPORT" && tokens.length === 1) {
    return { text: renderReport(summarize(registry.entries())) };
  }
  return { text: "ERR SYNTAX" };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOps(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split("\n")) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const result = handle(tokens, registry, ops);
    if (result.text !== undefined) {
      console.log(result.text);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}
