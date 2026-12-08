"use strict";

const fs = require("fs");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { renderResults } = require("./search");
const { evaluateMetrics, renderReport } = require("./metrics");
const {
  createError,
  tokenize,
  parseId,
  parseRoot,
  parseQuality,
  parseBeats,
  parseInteger,
  parseFilter,
} = require("./lexer");

function buildReportRows(registry) {
  const rows = [];
  let previous = null;
  for (const cid of registry.order) {
    const chord = registry.items[cid];
    rows.push({
      cid,
      tension: domain.TENSION[chord.quality],
      beats: chord.beats,
      score: domain.chordScore(chord, previous),
    });
    previous = chord.root;
  }
  return rows;
}

function dispatch(tokens, registry, engine) {
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      throw createError("ERR SYNTAX");
    }
    return { lines: [], stop: true };
  }
  if (command === "DEFINE") {
    if (tokens.length !== 5) {
      throw createError("ERR SYNTAX");
    }
    const cid = parseId(tokens[1]);
    const root = parseRoot(tokens[2]);
    const quality = parseQuality(tokens[3]);
    const beats = parseBeats(tokens[4]);
    return { lines: engine.define(cid, root, quality, beats), stop: false };
  }
  if (command === "UPDATE") {
    if (tokens.length !== 4) {
      throw createError("ERR SYNTAX");
    }
    const cid = parseId(tokens[1]);
    return { lines: engine.update(cid, tokens[2].toLowerCase(), tokens[3]), stop: false };
  }
  if (command === "REMOVE") {
    if (tokens.length !== 2) {
      throw createError("ERR SYNTAX");
    }
    return { lines: engine.remove(parseId(tokens[1])), stop: false };
  }
  if (command === "ROLLBACK") {
    if (tokens.length !== 2) {
      throw createError("ERR SYNTAX");
    }
    const steps = parseInteger(tokens[1], 1, 1000, "ERR BAD_VALUE");
    return { lines: engine.rollback(steps), stop: false };
  }
  if (command === "FILTER") {
    return { lines: renderResults(registry, parseFilter(tokens.slice(1))), stop: false };
  }
  if (command === "SUGGEST") {
    if (tokens.length !== 2) {
      throw createError("ERR SYNTAX");
    }
    return { lines: engine.suggest(parseId(tokens[1])), stop: false };
  }
  if (command === "REPORT") {
    if (tokens.length !== 1) {
      throw createError("ERR SYNTAX");
    }
    const rows = buildReportRows(registry);
    return { lines: renderReport(evaluateMetrics(rows)), stop: false };
  }
  throw createError("ERR UNKNOWN_COMMAND");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const output = [];
  let stop = false;
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    try {
      const result = dispatch(tokens, registry, engine);
      for (const line of result.lines) {
        output.push(line);
      }
      if (result.stop) {
        stop = true;
        break;
      }
    } catch (error) {
      if (error && typeof error.code === "string" && error.code.startsWith("ERR ")) {
        output.push(error.code);
      } else {
        output.push("ERR SYNTAX");
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

main();
