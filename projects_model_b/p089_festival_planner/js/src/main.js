"use strict";

const fs = require("fs");
const { ProtocolError, parseLine, requireArgs, rejectUnknown, parseIntArg } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal, renderEntries } = require("./journal");
const { applyInit, applyBook, applyUpdate, applyRemove, applyRun, applyRollback } = require("./ops");
const { evaluateLineup, evaluateLeaderboard } = require("./search");
const { evaluateSummary } = require("./metrics");

function handleReport(registry, journal, parsed) {
  const mode = (parsed.args.mode || "summary").toLowerCase();
  if (mode === "summary") {
    rejectUnknown(parsed, ["mode"]);
    return evaluateSummary(registry).lines;
  }
  if (mode === "lineup") {
    rejectUnknown(parsed, ["mode", "genre", "sort", "limit"]);
    return evaluateLineup(registry, parsed);
  }
  if (mode === "leaderboard") {
    rejectUnknown(parsed, ["mode", "limit"]);
    return evaluateLeaderboard(registry, parsed);
  }
  if (mode === "journal") {
    rejectUnknown(parsed, ["mode", "limit"]);
    const limit = Object.prototype.hasOwnProperty.call(parsed.args, "limit")
      ? parseIntArg(parsed, "limit", 1, 50) : 10;
    return renderEntries(journal, limit);
  }
  throw new ProtocolError("ARG");
}

function dispatch(registry, journal, parsed) {
  if (parsed.command === "INIT") return applyInit(registry, journal, parsed);
  if (parsed.command === "BOOK") return applyBook(registry, journal, parsed);
  if (parsed.command === "UPDATE") return applyUpdate(registry, journal, parsed);
  if (parsed.command === "REMOVE") return applyRemove(registry, journal, parsed);
  if (parsed.command === "RUN") return applyRun(registry, journal, parsed);
  if (parsed.command === "ROLLBACK") return applyRollback(registry, journal, parsed);
  if (parsed.command === "REPORT") {
    if (!registry.initialized) throw new ProtocolError("STATE");
    return { ok: true, lines: handleReport(registry, journal, parsed), stop: false };
  }
  throw new ProtocolError("COMMAND");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const journal = createJournal();
  for (const raw of input.split(/\r?\n/)) {
    if (!raw.trim()) continue;
    try {
      const parsed = parseLine(raw);
      if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
      const result = dispatch(registry, journal, parsed);
      for (const line of result.lines) console.log(line);
    } catch (error) {
      if (error instanceof ProtocolError) console.log(`ERR ${error.code}`);
      else console.log("ERR INTERNAL");
    }
  }
}

main();
