"use strict";

const fs = require("fs");
const { ERR_BAD_ARG, requireKeys, scanLine, validId } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { collectFilter, collectLeaderboard } = require("./search");
const { renderFilter, renderInspect, renderLeaderboard, renderReport } = require("./metrics");

function createSession() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  return { registry, journal, engine };
}

function applyFilter(args, session) {
  const result = collectFilter(session.registry, args);
  if (!result.ok) {
    return { lines: [result.error] };
  }
  return { lines: renderFilter(result.rows, session.registry) };
}

function applyLeaderboard(args, session) {
  const result = collectLeaderboard(session.registry, args);
  if (!result.ok) {
    return { lines: [result.error] };
  }
  return { lines: renderLeaderboard(result.ranked, result.limit) };
}

function applyReport(args, session) {
  const surface = requireKeys(args, []);
  return { lines: surface ? [surface] : renderReport(session.registry) };
}

function applyInspect(args, session) {
  const surface = requireKeys(args, ["id"]);
  if (surface) {
    return { lines: [surface] };
  }
  if (!validId(args.id)) {
    return { lines: [ERR_BAD_ARG] };
  }
  const folder = session.registry.lookup(args.id);
  if (folder === undefined) {
    return { lines: ["ERR NOT_FOUND"] };
  }
  return { lines: renderInspect(folder, session.registry) };
}

const ROUTES = {
  REGISTER: (args, session) => session.engine.register(args),
  UPDATE: (args, session) => session.engine.update(args),
  REMOVE: (args, session) => session.engine.remove(args),
  ROLLBACK: (args, session) => session.engine.rollback(args),
  FILTER: applyFilter,
  LEADERBOARD: applyLeaderboard,
  REPORT: applyReport,
  INSPECT: applyInspect,
};

function handleLine(line, session, emit) {
  const scan = scanLine(line);
  if (scan.command === "") {
    return { stop: false };
  }
  if (scan.command === "EXIT" || scan.command === "QUIT") {
    return { stop: true };
  }
  if (!Object.prototype.hasOwnProperty.call(ROUTES, scan.command)) {
    emit("ERR UNKNOWN_CMD");
    return { stop: false };
  }
  if (scan.error !== null) {
    emit(scan.error);
    return { stop: false };
  }
  const result = ROUTES[scan.command](scan.args, session);
  for (const line of result.lines) {
    emit(line);
  }
  return { stop: false };
}

function run(text) {
  const session = createSession();
  const output = [];
  const emit = (line) => output.push(line);
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    if (handleLine(lines[i], session, emit).stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run(fs.readFileSync(0, "utf8"));
}

module.exports = { createSession, handleLine, run };
