"use strict";
const fs = require("fs");
const { tokenize, parseInteger, requireKeys, onlyKeys } = require("./lexer");
const { captureState, statusOf } = require("./domain");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { formatStats } = require("./metrics");
const { select, renderTop, validKind, validSort } = require("./search");

function report(app, journal, args) {
  const missing = requireKeys(args, ["mode"]);
  if (missing) return { lines: [], err: missing };
  const mode = args.mode;
  if (mode === "state" || mode === "stats") {
    const schema = onlyKeys(args, ["mode"]);
    if (schema) return { lines: [], err: schema };
    if (mode === "state") {
      const state = app.state;
      return { lines: [`STATE budget=${state.budget} target=${state.target} reputation=${state.reputation} ticks=${state.ticks} facilities=${app.registry.count()} guests=${state.guests} revenue=${state.revenue} version=${journal.version()} status=${statusOf(state)}`], err: null };
    }
    return { lines: [formatStats(app.registry.all())], err: null };
  }
  if (mode === "top") {
    const schema = onlyKeys(args, ["mode", "kind", "limit", "sort"]);
    if (schema) return { lines: [], err: schema };
    const kind = args.kind === undefined ? "all" : args.kind;
    if (!validKind(kind)) return { lines: [], err: "KIND" };
    const sortKey = args.sort === undefined ? "appeal" : args.sort;
    if (!validSort(sortKey)) return { lines: [], err: "ARG" };
    const limit = parseInteger(args.limit === undefined ? "3" : args.limit, 0, 100);
    if (limit.err) return { lines: [], err: limit.err };
    return { lines: renderTop(select(app.registry.all(), kind, sortKey, limit.value)), err: null };
  }
  return { lines: [], err: "ARG" };
}

function handle(app, journal, cmd, args) {
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(args).length) return { lines: ["ERR ARG"], stop: false };
    return { lines: [], stop: true };
  }
  if (cmd === "INIT") {
    const result = app.init(args);
    if (result.err) return { lines: ["ERR " + result.err], stop: false };
    journal.reset(captureState(app.state, app.registry));
    return { lines: result.lines, stop: false };
  }
  if (!app.ready) return { lines: ["ERR INIT"], stop: false };
  let result;
  if (cmd === "REPORT") result = report(app, journal, args);
  else if (cmd === "ROLLBACK") result = app.rollback(journal, args);
  else if (cmd === "BUILD") result = app.build(args);
  else if (cmd === "UPDATE") result = app.update(args);
  else if (cmd === "REMOVE") result = app.remove(args);
  else if (cmd === "TICK") result = app.tick(args);
  else return { lines: ["ERR UNKNOWN"], stop: false };
  if (result.err) return { lines: ["ERR " + result.err], stop: false };
  if (["BUILD", "UPDATE", "REMOVE", "TICK"].includes(cmd)) {
    journal.record(captureState(app.state, app.registry));
  }
  return { lines: result.lines, stop: false };
}

function run() {
  const app = createOperations();
  const journal = createJournal();
  const output = [];
  const lines = fs.readFileSync(0, "utf8").split("\n");
  for (const raw of lines) {
    const parsed = tokenize(raw);
    if (parsed.err) {
      output.push("ERR " + parsed.err);
      continue;
    }
    if (!parsed.cmd) continue;
    const result = handle(app, journal, parsed.cmd, parsed.args);
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length) process.stdout.write(output.join("\n") + "\n");
}

run();
