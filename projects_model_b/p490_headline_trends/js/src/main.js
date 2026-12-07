"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createSearchEngine } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(verb, fields, engine, searcher, metrics) {
  if (verb === "EXIT" || verb === "QUIT") return { lines: [], stop: true };
  if (verb === "REGISTER") return { lines: engine.register(fields).lines, stop: false };
  if (verb === "UPDATE") return { lines: engine.update(fields).lines, stop: false };
  if (verb === "REMOVE") return { lines: engine.remove(fields).lines, stop: false };
  if (verb === "ROLLBACK") return { lines: engine.rollback(fields).lines, stop: false };
  if (verb === "FILTER") return { lines: searcher.filter(fields).lines, stop: false };
  if (verb === "LEADERBOARD") return { lines: searcher.leaderboard(fields).lines, stop: false };
  if (verb === "REPORT") return { lines: metrics.report(fields).lines, stop: false };
  if (verb === "INSPECT") return { lines: metrics.inspect(fields).lines, stop: false };
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function runStream(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const searcher = createSearchEngine(registry);
  const metrics = evaluateMetrics(registry);
  const out = [];
  const raws = text.split("\n");
  let index = 0;
  while (index < raws.length) {
    const line = raws[index].trim();
    index += 1;
    if (line === "") continue;
    const parsed = lexer.tokenize(line);
    if (parsed.verb === null) continue;
    const collected = lexer.collect(parsed.fields);
    if (collected.error) {
      out.push("ERR " + collected.error);
      continue;
    }
    const result = dispatch(parsed.verb, collected.fields, engine, searcher, metrics);
    for (const row of result.lines) out.push(row);
    if (result.stop) break;
  }
  return out.join("\n") + (out.length > 0 ? "\n" : "");
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  const rendered = runStream(text);
  process.stdout.write(rendered);
  return 0;
}

process.exitCode = main();

module.exports = { dispatch, runStream };
