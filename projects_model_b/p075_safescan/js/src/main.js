"use strict";

const fs = require("fs");
const { splitLine, parseId, parseUint } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { FILTER_MODES, decodeFilter, filterLines, leaderboardLines } = require("./search");
const { computeStats, formatReport, formatRecord } = require("./metrics");

const NUMERIC_MODES = ["minrisk", "maxrisk", "minsize"];

function createShell() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);

  function reject(code) {
    return { ok: false, lines: ["ERR " + code], stop: false };
  }

  function reply(lines) {
    return { ok: true, lines: lines, stop: false };
  }

  function inspect(args) {
    if (args.length !== 1) return reject("SYNTAX");
    const rid = parseId(args[0]);
    if (rid === null) return reject("ARG");
    const record = registry.get(rid);
    if (record === undefined) return reject("NOTFOUND");
    return reply([formatRecord(record)]);
  }

  function filter(args) {
    if (args.length !== 2) return reject("SYNTAX");
    const mode = args[0].toLowerCase();
    if (FILTER_MODES.indexOf(mode) < 0) return reject("ARG");
    const needle = decodeFilter(mode, args[1]);
    if (needle === null) {
      return reject(NUMERIC_MODES.indexOf(mode) >= 0 ? "BOUNDS" : "ARG");
    }
    const rows = filterLines(registry.all(), mode, needle);
    return reply(rows.length > 0 ? rows : ["EMPTY"]);
  }

  function leaderboard(args) {
    if (args.length !== 1) return reject("SYNTAX");
    const k = parseUint(args[0], 1, 64);
    if (k === null) return reject("BOUNDS");
    if (registry.size() === 0) return reply(["EMPTY"]);
    return reply(leaderboardLines(registry.all(), k));
  }

  function dispatch(verb, args) {
    if (verb === null) return reject("SYNTAX");
    if (verb === "EXIT" || verb === "QUIT") {
      if (args.length > 0) return reject("SYNTAX");
      return { ok: true, lines: [], stop: true };
    }
    if (verb === "REPORT") {
      if (args.length > 0) return reject("SYNTAX");
      return reply(formatReport(computeStats(registry.all())));
    }
    if (verb === "INSPECT") return inspect(args);
    if (verb === "FILTER") return filter(args);
    if (verb === "LEADERBOARD") return leaderboard(args);
    if (verb === "REGISTER" || verb === "UPDATE" || verb === "REMOVE" || verb === "ROLLBACK") {
      const result = engine.execute(verb, args);
      return { ok: result.ok, lines: result.lines, stop: false };
    }
    return reject("UNKNOWN");
  }

  return { registry, journal, dispatch };
}

function run() {
  const shell = createShell();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const raw of lines) {
    if (raw.trim() === "") continue;
    const parsed = splitLine(raw);
    const result = shell.dispatch(parsed.verb, parsed.args);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { createShell, run };
