"use strict";

const fs = require("fs");

const { MAX_LINES, MAX_PRIORITY, MIN_PRIORITY } = require("./domain");
const {
  lexError,
  parseCommand,
  parseIdent,
  parseInteger,
  parsePairs,
  requireKeys,
  tokenize,
} = require("./lexer");
const { computeScore, formatDetail } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { resolveStatus, runFilter } = require("./search");

const ALLOWED = {
  CREATE: ["id", "owner", "lines", "priority"],
  REVIEW: ["id", "lines"],
  CONFLICT: ["id", "delta"],
  MERGE: ["id"],
  REPORT: ["id"],
  FILTER: ["min_score", "status", "top"],
  ROLLBACK: ["steps"],
};

function handleCreate(engine, pairs) {
  const fields = requireKeys(pairs, ALLOWED.CREATE);
  const workspace = engine.create(
    parseIdent(fields.id),
    parseIdent(fields.owner, 12),
    parseInteger(fields.lines, 0, MAX_LINES),
    parseInteger(fields.priority, MIN_PRIORITY, MAX_PRIORITY),
  );
  return {
    ok: true,
    stop: false,
    lines: ["OK CREATE id=" + workspace.eid + " rev=" + workspace.rev +
      " status=" + workspace.status + " score=" + computeScore(workspace)],
  };
}

function handleReview(engine, pairs) {
  const fields = requireKeys(pairs, ALLOWED.REVIEW);
  const workspace = engine.review(parseIdent(fields.id), parseInteger(fields.lines, 1, MAX_LINES));
  return {
    ok: true,
    stop: false,
    lines: ["OK REVIEW id=" + workspace.eid + " reviewed=" + workspace.reviewed +
      " coverage_bp=" + (workspace.lines <= 0 ? 0 : Math.floor((workspace.reviewed * 10000) / workspace.lines)) +
      " score=" + computeScore(workspace)],
  };
}

function handleConflict(engine, pairs) {
  const fields = requireKeys(pairs, ALLOWED.CONFLICT);
  const delta = parseInteger(fields.delta, -10, 10);
  if (delta === 0) {
    throw lexError("ARG");
  }
  const workspace = engine.conflict(parseIdent(fields.id), delta);
  return {
    ok: true,
    stop: false,
    lines: ["OK CONFLICT id=" + workspace.eid + " conflicts=" + workspace.conflicts +
      " score=" + computeScore(workspace)],
  };
}

function handleMerge(engine, pairs) {
  const fields = requireKeys(pairs, ALLOWED.MERGE);
  const workspace = engine.merge(parseIdent(fields.id));
  return {
    ok: true,
    stop: false,
    lines: ["OK MERGE id=" + workspace.eid + " rev=" + workspace.rev +
      " status=" + workspace.status + " score=" + computeScore(workspace)],
  };
}

function handleReport(engine, pairs) {
  const fields = requireKeys(pairs, ALLOWED.REPORT);
  return { ok: true, stop: false, lines: [formatDetail(engine.lookup(parseIdent(fields.id)))] };
}

function handleFilter(engine, pairs) {
  requireKeys(pairs, ["min_score"]);
  const minScore = parseInteger(pairs.min_score, 0, 100);
  const statusFilter = pairs.status === undefined ? null : resolveStatus(pairs.status);
  const limit = pairs.top === undefined ? null : parseInteger(pairs.top, 1, 200);
  return { ok: true, stop: false, lines: runFilter(engine.registry, minScore, statusFilter, limit) };
}

function handleRollback(engine, pairs) {
  const fields = requireKeys(pairs, ALLOWED.ROLLBACK);
  const restored = engine.rollback(parseInteger(fields.steps, 1, 20000));
  return {
    ok: true,
    stop: false,
    lines: ["OK ROLLBACK steps=" + restored + " remaining=" + engine.journal.size()],
  };
}

function buildHandlers() {
  const table = new Map();
  table.set("CREATE", handleCreate);
  table.set("REVIEW", handleReview);
  table.set("CONFLICT", handleConflict);
  table.set("MERGE", handleMerge);
  table.set("REPORT", handleReport);
  table.set("FILTER", handleFilter);
  table.set("ROLLBACK", handleRollback);
  return table;
}

const HANDLERS = buildHandlers();

function dispatch(engine, command, tokens) {
  const handler = HANDLERS.get(command);
  if (handler === undefined) {
    throw lexError("UNKNOWN");
  }
  return handler(engine, parsePairs(tokens, ALLOWED[command]));
}

function main() {
  const engine = createOperations(createRegistry(), createJournal());
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  for (let index = 0; index < rows.length; index += 1) {
    const text = rows[index].trim();
    if (text.length === 0) {
      continue;
    }
    try {
      const tokens = tokenize(text);
      const command = parseCommand(tokens);
      if (command === "EXIT" || command === "QUIT") {
        console.log("BYE");
        return 0;
      }
      const result = dispatch(engine, command, tokens.slice(1));
      for (const line of result.lines) {
        console.log(line);
      }
    } catch (error) {
      const code = error && error.code ? error.code : "ARG";
      console.log("ERR " + code);
    }
  }
  return 0;
}

process.exitCode = main();
