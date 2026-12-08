"use strict";

const fs = require("fs");
const { parseLine, parseInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { applyMutation, rebuild } = require("./ops");
const { renderStore, renderStats } = require("./metrics");
const search = require("./search");

const MUTATIONS = new Set(["OPEN", "BUY", "PRICE", "CAMPAIGN", "STEP"]);

function handleReport(reg, args) {
  if (args.length === 0) return ["ERR ARG"];
  const mode = args[0].toUpperCase();
  if (mode === "ALL" && args.length === 1) return search.allReport(reg);
  if (mode === "STATS" && args.length === 1) return [renderStats(reg)];
  if (mode === "STORE" && args.length === 2) {
    const store = reg.find(args[1]);
    if (store === null) return ["ERR NOT_FOUND"];
    return [renderStore(store)].concat(search.inventoryLines(store));
  }
  if (mode === "REGION" && args.length === 2) {
    return search.regionReport(reg, args[1]);
  }
  if (mode === "RANK" && (args.length === 1 || args.length === 2)) {
    let limit = 3;
    if (args.length === 2) {
      limit = parseInteger(args[1], 1, 20);
      if (limit === null) return ["ERR ARG"];
    }
    return search.rankReport(reg, limit);
  }
  return ["ERR ARG"];
}

function handleUndo(reg, log, args) {
  if (args.length > 1) return ["ERR ARG"];
  let count = 1;
  if (args.length === 1) {
    count = parseInteger(args[0], 1, 100);
    if (count === null) return ["ERR ARG"];
  }
  if (log.size() === 0) return ["ERR EMPTY"];
  if (count > log.size()) return ["ERR RANGE"];
  const retained = log.rollback(count);
  if (retained === null || !rebuild(reg, retained)) return ["ERR STATE"];
  return [`OK UNDO REMOVED=${count} HISTORY=${log.size()}`];
}

function route(reg, log, line) {
  const parsed = parseLine(line);
  if (parsed === null) return { lines: [], stop: false };
  if (!parsed.ok) return { lines: [`ERR ${parsed.code}`], stop: false };
  if (parsed.cmd === "EXIT" || parsed.cmd === "QUIT") {
    if (parsed.args.length > 0) return { lines: ["ERR ARG"], stop: false };
    return { lines: [], stop: true };
  }
  if (MUTATIONS.has(parsed.cmd)) {
    const result = applyMutation(reg, parsed, log, true);
    return { lines: [result.ok ? result.line : `ERR ${result.code}`], stop: false };
  }
  if (parsed.cmd === "UNDO") {
    return { lines: handleUndo(reg, log, parsed.args), stop: false };
  }
  if (parsed.cmd === "REPORT") {
    return { lines: handleReport(reg, parsed.args), stop: false };
  }
  return { lines: ["ERR STATE"], stop: false };
}

function run() {
  const reg = createRegistry();
  const log = createJournal();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  for (const row of rows) {
    if (!row.trim()) continue;
    let decision;
    try {
      decision = route(reg, log, row);
    } catch (error) {
      decision = { lines: ["ERR STATE"], stop: false };
    }
    for (const text of decision.lines) process.stdout.write(text + "\n");
    if (decision.stop) break;
  }
}

run();
