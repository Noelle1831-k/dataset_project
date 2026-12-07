"use strict";

const fs = require("fs");

const { createJournal } = require("./journal");
const { splitFields, decodeInt, decodeLabel, checkKeys, take, lexError, renderError } = require("./lexer");
const { METRICS, filterFeeds, leaderboard } = require("./search");
const { reportStats, renderFeedRow, renderFilterHeader, renderLeaderboardHeader, renderOutlier, renderRank, renderReport } = require("./metrics");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const STOP_COMMANDS = ["EXIT", "QUIT"];
const hasOwn = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function decodeMetric(fields) {
  const metric = take(fields, "metric");
  if (!METRICS.includes(metric)) {
    throw lexError("ERR BAD_ARG", "field=metric");
  }
  return metric;
}

function optional(fields, key, decoder) {
  if (!hasOwn(fields, key)) {
    return undefined;
  }
  return decoder(fields[key]);
}

function runFilter(registry, fields) {
  checkKeys(fields, ["zone", "cls", "min_dwell", "max_conf"]);
  const rows = filterFeeds(registry, {
    zone: optional(fields, "zone", (value) => decodeLabel(value, "zone")),
    cls: optional(fields, "cls", (value) => decodeLabel(value, "cls")),
    minDwell: optional(fields, "min_dwell", (value) => decodeInt(value, 0, 600000, "min_dwell")),
    maxConf: optional(fields, "max_conf", (value) => decodeInt(value, 0, 10000, "max_conf")),
  });
  const lines = [renderFilterHeader(rows.length)];
  rows.forEach((row) => lines.push(renderFeedRow(row.feed, row.count, row.dwell, row.motion)));
  return lines;
}

function runLeaderboard(registry, fields) {
  checkKeys(fields, ["metric", "k", "zone", "cls"]);
  const metric = decodeMetric(fields);
  const k = decodeInt(take(fields, "k"), 1, 10, "k");
  const rows = leaderboard(registry, metric, k, {
    zone: optional(fields, "zone", (value) => decodeLabel(value, "zone")),
    cls: optional(fields, "cls", (value) => decodeLabel(value, "cls")),
  });
  const lines = [renderLeaderboardHeader(metric, rows.length)];
  rows.forEach((row, index) => lines.push(renderRank(index + 1, row.cam, row.value)));
  return lines;
}

function runReport(registry, fields) {
  checkKeys(fields, ["metric", "cls"]);
  const metric = decodeMetric(fields);
  const cls = optional(fields, "cls", (value) => decodeLabel(value, "cls"));
  const { stats, rows } = reportStats(registry, metric, cls);
  const lines = [renderReport(metric, stats)];
  rows.forEach((row) => lines.push(renderOutlier(row.cam, row.value)));
  return lines;
}

function dispatch(state, cmd, fields) {
  if (cmd === "REGISTER") {
    return state.engine.register(fields);
  }
  if (cmd === "INGEST") {
    return state.engine.ingest(fields);
  }
  if (cmd === "UPDATE") {
    return state.engine.update(fields);
  }
  if (cmd === "REMOVE") {
    return state.engine.remove(fields);
  }
  if (cmd === "ROLLBACK") {
    return state.engine.rollback(fields);
  }
  if (cmd === "FILTER") {
    return runFilter(state.registry, fields);
  }
  if (cmd === "LEADERBOARD") {
    return runLeaderboard(state.registry, fields);
  }
  if (cmd === "REPORT") {
    return runReport(state.registry, fields);
  }
  throw lexError("ERR UNKNOWN_CMD", `cmd=${cmd}`);
}

function handleLine(state, text) {
  try {
    const { cmd, fields } = splitFields(text);
    if (STOP_COMMANDS.includes(cmd)) {
      return { ok: true, lines: [], stop: true };
    }
    return { ok: true, lines: dispatch(state, cmd, fields), stop: false };
  } catch (error) {
    return { ok: false, lines: [renderError(error)], stop: false };
  }
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const state = { registry, journal, engine };
  const lines = [];
  const rows = text.split("\n");
  let index = 0;
  while (index < rows.length) {
    const textLine = rows[index].trim();
    index += 1;
    if (textLine === "") {
      continue;
    }
    const outcome = handleLine(state, textLine);
    for (const produced of outcome.lines) {
      lines.push(produced);
    }
    if (outcome.stop) {
      break;
    }
  }
  return lines;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, dispatch, handleLine };
