"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function createSchedulerApp() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);

  function dispatch(line) {
    const lexed = lexer.decodeLine(line);
    if (lexed.error === "EMPTY_LINE") return { lines: [], stop: false };
    if (lexed.error) return { lines: [`ERR ${lexed.error}`], stop: false };
    if (lexed.command === "EXIT" || lexed.command === "QUIT") {
      return { lines: [], stop: true };
    }
    const values = lexer.tokenMap(lexed.tokens);
    let result = null;
    if (lexed.command === "REGISTER") result = engine.register(values);
    if (lexed.command === "UPDATE") result = engine.update(values);
    if (lexed.command === "ASSIGN") result = engine.assign(values);
    if (lexed.command === "PROGRESS") result = engine.progress(values);
    if (result) {
      return { lines: [result.error ? `ERR ${result.error}` : result.message], stop: false };
    }
    if (lexed.command === "FILTER") {
      const filtered = search.filterTasks(registry, values);
      return { lines: filtered.error ? [`ERR ${filtered.error}`] : filtered.lines, stop: false };
    }
    if (lexed.command === "LEADERBOARD") {
      const err = lexer.requireKeys(values, ["top"], ["top"]);
      if (err) return { lines: [`ERR ${err}`], stop: false };
      const top = lexer.parseInteger(values.top, 1, 20);
      if (top === null) return { lines: ["ERR RANGE"], stop: false };
      return { lines: metrics.leaderboard(registry, top), stop: false };
    }
    if (lexed.command === "ROLLBACK") {
      const err = lexer.requireKeys(values, ["steps"], ["steps"]);
      if (err) return { lines: [`ERR ${err}`], stop: false };
      const steps = lexer.parseInteger(values.steps, 1, 1000);
      if (steps === null) return { lines: ["ERR RANGE"], stop: false };
      const undone = journal.undo(steps, registry);
      if (!undone.ok) return { lines: ["ERR EMPTY"], stop: false };
      return { lines: [`ROLLBACK undone=${undone.undone} revision=${undone.revision}`], stop: false };
    }
    return { lines: ["ERR SYNTAX"], stop: false };
  }

  return { registry, journal, engine, dispatch };
}

function run() {
  const app = createSchedulerApp();
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    let result;
    try {
      result = app.dispatch(raw);
    } catch (error) {
      result = { lines: ["ERR SYNTAX"], stop: false };
    }
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
}

if (require.main === module) {
  run();
}

module.exports = { createSchedulerApp, run };
