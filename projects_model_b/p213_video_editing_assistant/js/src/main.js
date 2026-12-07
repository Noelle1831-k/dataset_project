"use strict";

const fs = require("fs");
const { ACTIONS, SORTS, METRICS } = require("./domain");
const { LexError, splitLine, parseIntField, parseId, parseEnum,
  requireRange, rejectKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterLines, leaderboard } = require("./search");
const { reportLines } = require("./metrics");

function handle(context, command, pairs) {
  const engine = context.engine;
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  try {
    if (command === "REGISTER") {
      rejectKeys(pairs, ["id", "dur", "quality", "motion", "tilt"]);
      const cid = parseId(pairs);
      const duration = requireRange(parseIntField(pairs, "dur"), 1000, 600000);
      const quality = requireRange(parseIntField(pairs, "quality"), 0, 100);
      const motion = requireRange(parseIntField(pairs, "motion"), 0, 100);
      const tilt = requireRange(parseIntField(pairs, "tilt"), 0, 100);
      return { lines: engine.register(cid, duration, quality, motion, tilt), stop: false };
    }
    if (command === "UPDATE") {
      rejectKeys(pairs, ["id", "quality", "motion", "tilt"]);
      const cid = parseId(pairs);
      const values = ["quality", "motion", "tilt"].map((key) =>
        key in pairs ? requireRange(parseIntField(pairs, key), 0, 100) : undefined);
      if (values.every((value) => value === undefined)) throw new LexError("ARG");
      return { lines: engine.update(cid, ...values), stop: false };
    }
    if (command === "REMOVE") {
      rejectKeys(pairs, ["id"]);
      return { lines: engine.remove(parseId(pairs)), stop: false };
    }
    if (command === "ROLLBACK") {
      rejectKeys(pairs, ["n"]);
      return { lines: engine.rollback(requireRange(parseIntField(pairs, "n"), 1, 64)),
        stop: false };
    }
    if (command === "FILTER") {
      rejectKeys(pairs, ["qmin", "qmax", "dmax", "action", "sort", "order", "k"]);
      const qmin = requireRange(parseIntField(pairs, "qmin", false, 0), 0, 100);
      const qmax = requireRange(parseIntField(pairs, "qmax", false, 100), 0, 100);
      const dmax = requireRange(parseIntField(pairs, "dmax", false, 600000), 1, 600000);
      let action = parseEnum(pairs, "action", ACTIONS.map((item) => item.toLowerCase()),
        false, undefined);
      action = action === undefined ? undefined : action.toUpperCase();
      const sortKey = parseEnum(pairs, "sort", SORTS, false, "score");
      const order = parseEnum(pairs, "order", ["asc", "desc"], false, "desc");
      const limit = requireRange(parseIntField(pairs, "k", false, 100), 0, 100);
      const lines = filterLines(context.registry.all(), { qmin, qmax, dmax, action,
        sortKey, descending: order === "desc", limit });
      return { lines, stop: false };
    }
    if (command === "LEADERBOARD") {
      rejectKeys(pairs, ["k", "metric", "order"]);
      const limit = requireRange(parseIntField(pairs, "k"), 1, 50);
      const metric = parseEnum(pairs, "metric", METRICS, false, "score");
      const order = parseEnum(pairs, "order", ["asc", "desc"], false, "desc");
      const rows = leaderboard(context.registry.all(), limit, metric, order === "desc");
      return { lines: [`COUNT ${rows.length}`, ...rows], stop: false };
    }
    if (command === "REPORT") {
      if (Object.keys(pairs).length !== 0) throw new LexError("ARG");
      return { lines: reportLines(context.registry.all()), stop: false };
    }
    return { lines: ["ERR CMD"], stop: false };
  } catch (error) {
    const code = error instanceof LexError ? error.code : "ARG";
    return { lines: ["ERR " + code], stop: false };
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const context = { registry, engine: createOperationEngine(registry, journal) };
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  let index = 0;
  while (index < lines.length) {
    const line = lines[index];
    index += 1;
    try {
      const parsed = splitLine(line);
      if (parsed === null) continue;
      const result = handle(context, parsed.command, parsed.pairs);
      if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
      if (result.stop) break;
    } catch (error) {
      process.stdout.write("ERR " + (error.code || "ARG") + "\n");
    }
  }
  return 0;
}

if (require.main === module) main();
module.exports = { handle, main };
