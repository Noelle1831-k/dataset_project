"use strict";

const fs = require("fs");

const { inRange } = require("./domain");
const { createJournal } = require("./journal");
const { parseLine, takeInt } = require("./lexer");
const metrics = require("./metrics");
const { dispatch } = require("./ops");
const { createRegistry } = require("./registry");
const search = require("./search");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal(registry);

  function rollback(args) {
    if (args.steps === undefined) return ["ERR ARG"];
    for (const key of Object.keys(args)) {
      if (key !== "steps") return ["ERR ARG"];
    }
    const read = takeInt(args, "steps", true, 1);
    if (read.err) return [`ERR ${read.err}`];
    if (read.value < 1) return ["ERR ARG"];
    const failure = journal.rollback(read.value);
    if (failure) return [`ERR ${failure}`];
    return [journal.describe(read.value)];
  }

  function filterCommand(args) {
    const allowed = ["field", "min", "max", "sort", "order", "limit"];
    for (const key of Object.keys(args)) {
      if (!allowed.includes(key)) return { err: "ARG", line: "" };
    }
    const field = (args.field === undefined ? "exposure" : args.field).toLowerCase();
    const sortField = (args.sort === undefined ? field : args.sort).toLowerCase();
    if (!search.FIELDS.includes(field) || !search.FIELDS.includes(sortField)) {
      return { err: "ARG", line: "" };
    }
    let low = -1000000000000000;
    let high = 1000000000000000;
    if (args.min !== undefined) {
      const read = takeInt(args, "min", false, 0);
      if (read.err) return { err: read.err, line: "" };
      low = read.value;
    }
    if (args.max !== undefined) {
      const read = takeInt(args, "max", false, 0);
      if (read.err) return { err: read.err, line: "" };
      high = read.value;
    }
    if (low > high) return { err: "RANGE", line: "" };
    const order = (args.order === undefined ? "asc" : args.order).toLowerCase();
    if (order !== "asc" && order !== "desc") return { err: "ARG", line: "" };
    let limit = 0;
    if (args.limit !== undefined) {
      const read = takeInt(args, "limit", false, 0);
      if (read.err) return { err: read.err, line: "" };
      if (!inRange(read.value, 0, 64)) return { err: "RANGE", line: "" };
      limit = read.value;
    }
    const picked = search.filterFrames(registry.framesList(), field, low, high,
      sortField, order === "desc", limit);
    const ids = picked.length === 0 ? "-" : picked.map((frame) => frame.fid).join(",");
    return {
      err: null,
      line: `OK FILTER field=${field} count=${picked.length} ids=${ids}`,
    };
  }

  function handle(command, args) {
    if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
    if (command === "ROLLBACK") return { lines: rollback(args), stop: false };
    if (command === "FILTER") {
      const result = filterCommand(args);
      return { lines: result.err ? [`ERR ${result.err}`] : [result.line], stop: false };
    }
    if (command === "REPORT") {
      const result = metrics.report(args, registry);
      return { lines: result.err ? [`ERR ${result.err}`] : result.lines, stop: false };
    }
    const result = dispatch(command, args, registry);
    if (result.err) return { lines: [`ERR ${result.err}`], stop: false };
    journal.record();
    return { lines: [result.line], stop: false };
  }

  return { handle, registry, journal };
}

function repl(engine, text) {
  const out = [];
  const parsed = { lines: [], stop: false };
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line === "") continue;
    const head = parseLine(line);
    if (head.err) {
      out.push(`ERR ${head.err}`);
      continue;
    }
    const result = engine.handle(head.command, head.args);
    for (const item of result.lines) out.push(item);
    if (result.stop) break;
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const lines = repl(engine, input);
  if (lines.length > 0) process.stdout.write(lines.join("\n") + "\n");
}

main();
