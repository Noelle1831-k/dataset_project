"use strict";

const fs = require("fs");
const domain = require("./domain");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const operations = require("./ops");
const registry = require("./registry");
const search = require("./search");

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function handleFilter(store, tokens) {
  const fields = lexer.parseFields(tokens);
  if (fields === null) {
    return ["ERR SYNTAX"];
  }
  const allowed = new Set(["min_score", "max_score", "label", "sort", "order"]);
  if (!lexer.noExtraFields(fields, allowed)) {
    return ["ERR ARG"];
  }
  const low = lexer.parseBounded(hasField(fields, "min_score") ? fields.min_score : "0", domain.MIN_SCORE, domain.MAX_SCORE);
  const high = lexer.parseBounded(hasField(fields, "max_score") ? fields.max_score : "10000", domain.MIN_SCORE, domain.MAX_SCORE);
  if (low === null || high === null) {
    return ["ERR ARG"];
  }
  if (low > high) {
    return ["ERR RANGE"];
  }
  const label = hasField(fields, "label") ? fields.label : null;
  if (label !== null && !lexer.validIdent(label, 24)) {
    return ["ERR ARG"];
  }
  const mode = hasField(fields, "sort") ? fields.sort : "start";
  const order = hasField(fields, "order") ? fields.order : "asc";
  if (!["score", "start", "id"].includes(mode) || !["asc", "desc"].includes(order)) {
    return ["ERR ARG"];
  }
  const selected = search.filterScenes(store.listAll(), low, high, label, mode, order);
  const lines = [`FILTER count=${selected.length}`];
  for (const scene of selected) {
    lines.push(metrics.renderScene("SCENE", scene));
  }
  return lines;
}

function handleLeaderboard(store, tokens) {
  const fields = lexer.parseFields(tokens);
  if (fields === null) {
    return ["ERR SYNTAX"];
  }
  if (Object.keys(fields).length !== 1 || !hasField(fields, "k")) {
    return ["ERR ARG"];
  }
  const limit = lexer.parseBounded(fields.k, 1, 1000);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const selected = search.leaderboard(store.listAll(), limit);
  const lines = [`LEADERBOARD count=${selected.length}`];
  selected.forEach((scene, index) => {
    lines.push(`RANK rank=${index + 1} id=${scene.ident} score=${scene.score} dur=${scene.duration} label=${scene.label}`);
  });
  return lines;
}

function handleLine(store, engine, raw, stop) {
  const tokens = lexer.tokenizeLine(raw);
  if (tokens.length === 0) {
    return { lines: [], stop };
  }
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(store, tokens.slice(1)), stop };
  }
  if (command === "LEADERBOARD") {
    return { lines: handleLeaderboard(store, tokens.slice(1)), stop };
  }
  if (command === "REPORT") {
    if (tokens.length > 1) {
      return { lines: ["ERR ARG"], stop };
    }
    return { lines: [metrics.renderReport(metrics.createMetricsCalculator(store.listAll()).summarize())], stop };
  }
  if (operations.MUTATIONS.has(command)) {
    return { lines: [engine.handle(command, tokens.slice(1)).line], stop };
  }
  return { lines: ["ERR CMD"], stop };
}

function main() {
  const store = registry.createRegistry();
  const log = journal.createJournal();
  const engine = operations.createOperationEngine(store, log);
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  let stop = false;
  for (const raw of input.split("\n")) {
    const result = handleLine(store, engine, raw, stop);
    stop = result.stop;
    output.push(...result.lines);
    if (stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
