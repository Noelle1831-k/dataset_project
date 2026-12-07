"use strict";

const fs = require("fs");
const { LexError, tokenize, expectKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createMetrics, formatState } = require("./metrics");
const { filterRows, leaderboardRows, reportLines } = require("./search");

function dispatch(engine, journal, verb, params) {
  if (verb === "REGISTER") return engine.register(params);
  if (verb === "BUILD") return engine.build(params);
  if (verb === "ACT") return engine.act(params);
  if (verb === "STEP") return engine.step(params);
  if (verb === "DIPLOMACY") return engine.diplomacy(params);
  if (verb === "ROLLBACK") return engine.rollback(params);
  if (verb === "QUERY") {
    const mode = params.mode;
    if (mode === "state") {
      expectKeys(params, ["mode"]);
      return { ok: true, code: "", lines: [formatState(engine.registry, engine.turns)] };
    }
    if (mode === "report") return { ok: true, code: "", lines: reportLines(engine.registry, params) };
    if (mode === "filter") return { ok: true, code: "", lines: filterRows(engine.registry, params) };
    if (mode === "leaderboard") return { ok: true, code: "", lines: leaderboardRows(engine.registry, params) };
    if (mode === "metrics") {
      expectKeys(params, ["mode"]);
      return { ok: true, code: "", lines: [createMetrics(engine.registry).rollup()] };
    }
    return { ok: false, code: "BAD_ARG", lines: [] };
  }
  return { ok: false, code: "SYNTAX", lines: [] };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    let parsed;
    try {
      parsed = tokenize(lines[index]);
    } catch (err) {
      if (err instanceof LexError) { output.push(`ERR ${err.code}`); continue; }
      throw err;
    }
    if (parsed === null) continue;
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
      if (Object.keys(parsed.params).length > 0) { output.push("ERR SYNTAX"); continue; }
      break;
    }
    let result;
    try {
      result = dispatch(engine, journal, parsed.verb, parsed.params);
    } catch (err) {
      if (err instanceof LexError) result = { ok: false, code: err.code, lines: [] };
      else throw err;
    }
    if (result.ok) output.push(...result.lines);
    else output.push(`ERR ${result.code}`);
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

run();
