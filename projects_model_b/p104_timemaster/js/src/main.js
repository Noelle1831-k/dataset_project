"use strict";

const fs = require("fs");
const { tokenize, decodeInt, hasKey, rejectUnknown } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const {
  selectForPlan, packSlots, leaderboardRows, renderPlan, renderLeaderboard,
} = require("./search");
const { evaluateMetrics, renderReport } = require("./metrics");

const EXIT_WORDS = ["EXIT", "QUIT"];

function doPlan(registry, args) {
  if (rejectUnknown(args, ["day", "limit"])) {
    return ["ERR ARG_SYNTAX"];
  }
  if (!hasKey(args, "day")) {
    return ["ERR ARG_MISSING"];
  }
  const day = decodeInt(args.day);
  if (day === undefined) {
    return ["ERR ARG_TYPE"];
  }
  if (day < 0 || day > 6) {
    return ["ERR RANGE"];
  }
  let limit = 3;
  if (hasKey(args, "limit")) {
    limit = decodeInt(args.limit);
    if (limit === undefined) {
      return ["ERR ARG_TYPE"];
    }
    if (limit < 1 || limit > 10) {
      return ["ERR RANGE"];
    }
  }
  const packed = packSlots(selectForPlan(registry, day, limit));
  return renderPlan(day, packed.slots, packed.total, packed.finish, packed.score);
}

function doReport(registry, args) {
  if (rejectUnknown(args, ["day"])) {
    return ["ERR ARG_SYNTAX"];
  }
  let scope = null;
  if (hasKey(args, "day") && args.day !== "all") {
    scope = decodeInt(args.day);
    if (scope === undefined) {
      return ["ERR ARG_TYPE"];
    }
    if (scope < 0 || scope > 6) {
      return ["ERR RANGE"];
    }
  }
  if (scope === null) {
    return [renderReport(evaluateMetrics(registry.all(), "all", registry.days().length))];
  }
  return [renderReport(evaluateMetrics(registry.dayTasks(scope), `d${scope}`, 1))];
}

function doLeaderboard(registry, args) {
  if (rejectUnknown(args, ["k", "day"])) {
    return ["ERR ARG_SYNTAX"];
  }
  let limit = 3;
  let dayFilter = null;
  if (hasKey(args, "k")) {
    limit = decodeInt(args.k);
    if (limit === undefined) {
      return ["ERR ARG_TYPE"];
    }
    if (limit < 1 || limit > 10) {
      return ["ERR RANGE"];
    }
  }
  if (hasKey(args, "day") && args.day !== "all") {
    dayFilter = decodeInt(args.day);
    if (dayFilter === undefined) {
      return ["ERR ARG_TYPE"];
    }
    if (dayFilter < 0 || dayFilter > 6) {
      return ["ERR RANGE"];
    }
  }
  return renderLeaderboard(leaderboardRows(registry, limit, dayFilter));
}

function doRollback(journal, registry, args) {
  if (rejectUnknown(args, ["n"])) {
    return ["ERR ARG_SYNTAX"];
  }
  if (!hasKey(args, "n")) {
    return ["ERR ARG_MISSING"];
  }
  const count = decodeInt(args.n);
  if (count === undefined) {
    return ["ERR ARG_TYPE"];
  }
  if (count < 1 || count > 50) {
    return ["ERR RANGE"];
  }
  const applied = journal.rollback(registry, count);
  return [`OK ROLLBACK requested=${count} applied=${applied} size=${journal.size()}`];
}

function dispatch(parsed, registry, journal, engine) {
  if (parsed.cmd === "REGISTER") {
    return engine.register(parsed.args);
  }
  if (parsed.cmd === "UPDATE") {
    return engine.update(parsed.args);
  }
  if (parsed.cmd === "REMOVE") {
    return engine.remove(parsed.args);
  }
  if (parsed.cmd === "PLAN") {
    return doPlan(registry, parsed.args);
  }
  if (parsed.cmd === "REPORT") {
    return doReport(registry, parsed.args);
  }
  if (parsed.cmd === "LEADERBOARD") {
    return doLeaderboard(registry, parsed.args);
  }
  if (parsed.cmd === "ROLLBACK") {
    return doRollback(journal, registry, parsed.args);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(source) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  const rows = source.split("\n");
  for (const raw of rows) {
    const parsed = tokenize(raw);
    if (parsed.error !== null) {
      output.push(`ERR ${parsed.error}`);
      continue;
    }
    if (parsed.cmd === "") {
      continue;
    }
    if (EXIT_WORDS.indexOf(parsed.cmd) >= 0) {
      break;
    }
    for (const line of dispatch(parsed, registry, journal, engine)) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

const source = fs.readFileSync(0, "utf8");
process.exitCode = run(source);
