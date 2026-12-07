"use strict";

const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterTrips, leaderboard } = require("./search");
const { computeReport, renderRank, renderRow } = require("./metrics");

function dispatch(engine, command) {
  const name = command.name;
  if (name === "EXIT" || name === "QUIT") return { lines: ["BYE"], stop: true };
  if (name === "ADD" || name === "UPDATE" || name === "REMOVE" || name === "ROLLBACK") {
    const result = engine[name.toLowerCase()](command.fields);
    return { lines: result.ok ? result.lines : ["ERR " + result.code], stop: false };
  }
  if (name === "FILTER") {
    const result = filterTrips(engine.registry.all(), command.fields);
    if (result.error) return { lines: ["ERR " + result.error], stop: false };
    const lines = ["FILTER count=" + result.rows.length];
    for (const trip of result.rows) lines.push(renderRow(trip));
    return { lines, stop: false };
  }
  if (name === "LEADERBOARD") {
    const result = leaderboard(engine.registry.all(), command.fields);
    if (result.error) return { lines: ["ERR " + result.error], stop: false };
    const lines = ["LEADERBOARD key=" + result.metric + " count=" + result.rows.length];
    result.rows.forEach((trip, index) => lines.push(renderRank(index + 1, trip, result.metric)));
    return { lines, stop: false };
  }
  if (name === "REPORT") {
    const result = computeReport(engine.registry.all(), command.fields);
    return { lines: [result.error ? "ERR " + result.error : result.line], stop: false };
  }
  return { lines: ["ERR BAD_CMD"], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split(/\r?\n/)) {
    let command;
    try {
      command = parseLine(raw);
    } catch (error) {
      console.log("ERR SYNTAX");
      continue;
    }
    if (command === null) continue;
    if (command.error) {
      console.log("ERR " + command.error);
      continue;
    }
    const response = dispatch(engine, command);
    for (const line of response.lines) console.log(line);
    if (response.stop) break;
  }
}

run();
