"use strict";

/** Table-style command router and the stdin -> stdout line loop. */

const fs = require("fs");
const { BASIS } = require("./domain");
const { createJournal } = require("./journal");
const { boundedInteger, decodeSport, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const metrics = require("./metrics");
const ops = require("./ops");
const search = require("./search");

const MUTATIONS = {
  REGISTER: ops.handleRegister,
  FEATURE: ops.handleFeature,
  PREDICT: ops.handlePredict,
  RESULT: ops.handleResult,
};

function handleFilter(registry, args) {
  /** FILTER <sport> <min_home_bp>: predicate scan with a probability floor. */
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const decoded = decodeSport(args[0]);
  if (decoded.code !== null) {
    return ["ERR " + decoded.code];
  }
  const minimum = boundedInteger(args[1], 0, BASIS);
  if (!minimum.ok) {
    return ["ERR " + minimum.code];
  }
  const rows = search.filterMatches(registry, decoded.sport, minimum.value);
  const lines = ["FILTER " + decoded.sport + " " + minimum.value + " COUNT=" + rows.length];
  for (const match of rows) {
    lines.push(match.mid + " " + match.pHome);
  }
  return lines;
}

function handleLeaderboard(registry, args) {
  /** LEADERBOARD <k>: top resolved fixtures by accuracy score. */
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = boundedInteger(args[0], 1, 1000);
  if (!limit.ok) {
    return ["ERR " + limit.code];
  }
  const rows = search.leaderboard(registry, limit.value);
  const lines = ["LEADERBOARD " + limit.value];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push((i + 1) + " " + rows[i].mid + " " + rows[i].score + " " + rows[i].hit);
  }
  return lines;
}

function handleReport(registry, args) {
  /** REPORT <id>: reasoning breakdown for a single fixture. */
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const match = registry.get(args[0]);
  if (match === null) {
    return ["ERR NOT_FOUND"];
  }
  return metrics.formatReport(match);
}

function handleRollback(registry, journal, args) {
  /** ROLLBACK <n>: replay the snapshot recorded n mutations ago. */
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const steps = boundedInteger(args[0], 1, 1000);
  if (!steps.ok) {
    return ["ERR " + steps.code];
  }
  const restored = journal.rollback(registry, steps.value);
  if (restored === null) {
    return ["ERR NO_HISTORY"];
  }
  return ["OK ROLLBACK " + steps.value + " RESTORED=" + restored];
}

function route(registry, journal, command) {
  /** Dispatch one tokenized command into {lines, stop}. */
  const verb = command.verb;
  const args = command.args;
  if (verb === "EXIT" || verb === "QUIT") {
    if (args.length > 0) {
      return { lines: ["ERR SYNTAX"], stop: true };
    }
    return { lines: [], stop: true };
  }
  if (verb === "STATS") {
    if (args.length > 0) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: metrics.evaluateMetrics(registry), stop: false };
  }
  if (verb === "FILTER") {
    return { lines: handleFilter(registry, args), stop: false };
  }
  if (verb === "LEADERBOARD") {
    return { lines: handleLeaderboard(registry, args), stop: false };
  }
  if (verb === "REPORT") {
    return { lines: handleReport(registry, args), stop: false };
  }
  if (verb === "ROLLBACK") {
    return { lines: handleRollback(registry, journal, args), stop: false };
  }
  if (Object.prototype.hasOwnProperty.call(MUTATIONS, verb)) {
    const outcome = MUTATIONS[verb](registry, args);
    if (!outcome.ok) {
      return { lines: outcome.lines, stop: false };
    }
    journal.record(registry);
    return { lines: outcome.lines, stop: false };
  }
  return { lines: ["ERR UNKNOWN_COMMAND"], stop: false };
}

function run() {
  /** Read every input line, dispatch, and emit buffered stdout deterministically. */
  const registry = createRegistry();
  const journal = createJournal(registry);
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  const pending = [];
  const chunks = text.split("\n");
  for (let i = 0; i < chunks.length; i += 1) {
    const command = tokenize(chunks[i]);
    if (command === null) {
      continue;
    }
    const outcome = route(registry, journal, command);
    for (const line of outcome.lines) {
      pending.push(line);
    }
    if (outcome.stop) {
      break;
    }
  }
  if (pending.length > 0) {
    process.stdout.write(pending.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = run();
