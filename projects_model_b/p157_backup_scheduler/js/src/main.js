"use strict";

// Table-driven command router and stdin-to-stdout protocol loop.
const fs = require("fs");
const { LexError, tokenize, splitPairs, requireKeys, rejectUnknown, parseInteger } = require("./lexer");
const { DomainError, STATUSES, checkFrequency } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterJobs, leaderboard } = require("./search");
const { renderJob, renderRank, renderInspect, renderReport } = require("./metrics");

const REGISTER_KEYS = ["id", "src", "dest", "freq", "size", "priority"];
const FILTER_KEYS = ["freq", "dest", "status", "min_size", "max_size"];

// Optional FILTER predicates are decoded once, strictly left to right.
function decodeBounds(pairs) {
  const bounds = {};
  for (const key of ["freq", "dest", "status"]) {
    if (pairs[key] !== undefined) bounds[key] = pairs[key];
  }
  if (bounds.freq !== undefined) bounds.freq = checkFrequency(bounds.freq);
  if (bounds.status !== undefined && STATUSES.indexOf(bounds.status) < 0) {
    throw new LexError("BAD_STATUS");
  }
  if (pairs.min_size !== undefined) {
    bounds.min_size = parseInteger(pairs.min_size, 0, 1000000, "BAD_SIZE");
  }
  if (pairs.max_size !== undefined) {
    bounds.max_size = parseInteger(pairs.max_size, 0, 1000000, "BAD_SIZE");
  }
  if (bounds.min_size !== undefined && bounds.max_size !== undefined) {
    if (bounds.min_size > bounds.max_size) throw new LexError("BAD_SIZE");
  }
  return bounds;
}

function dispatch(tokens, context) {
  const verb = tokens[0].toUpperCase();
  const pairs = splitPairs(tokens.slice(1));
  if (verb === "EXIT" || verb === "QUIT") {
    rejectUnknown(pairs, []);
    return { lines: [], stop: true };
  }
  if (verb === "REGISTER") {
    requireKeys(pairs, REGISTER_KEYS);
    rejectUnknown(pairs, REGISTER_KEYS);
    return { lines: context.engine.register(pairs), stop: false };
  }
  if (verb === "UPDATE") {
    requireKeys(pairs, ["id", "field", "value"]);
    rejectUnknown(pairs, ["id", "field", "value"]);
    return { lines: context.engine.update(pairs), stop: false };
  }
  if (verb === "REMOVE") {
    requireKeys(pairs, ["id"]);
    rejectUnknown(pairs, ["id"]);
    return { lines: context.engine.remove(pairs), stop: false };
  }
  if (verb === "RUN") {
    requireKeys(pairs, ["id", "result", "bytes"]);
    rejectUnknown(pairs, ["id", "result", "bytes"]);
    return { lines: context.engine.run(pairs), stop: false };
  }
  if (verb === "ROLLBACK") {
    requireKeys(pairs, ["steps"]);
    rejectUnknown(pairs, ["steps"]);
    return { lines: context.engine.rollback(pairs), stop: false };
  }
  if (verb === "FILTER") {
    rejectUnknown(pairs, FILTER_KEYS);
    const rows = filterJobs(context.registry, decodeBounds(pairs));
    const lines = ["FILTER count=" + rows.length];
    for (const job of rows) lines.push(renderJob(job));
    return { lines: lines, stop: false };
  }
  if (verb === "LEADERBOARD") {
    requireKeys(pairs, ["top"]);
    rejectUnknown(pairs, ["top"]);
    const top = parseInteger(pairs.top, 1, 50, "BAD_TOP");
    const rows = leaderboard(context.registry, top);
    const lines = ["LEADERBOARD top=" + top];
    rows.forEach((job, index) => lines.push(renderRank(index + 1, job)));
    return { lines: lines, stop: false };
  }
  if (verb === "REPORT") {
    rejectUnknown(pairs, []);
    return { lines: renderReport(context.registry, context.journal), stop: false };
  }
  if (verb === "INSPECT") {
    requireKeys(pairs, ["id"]);
    rejectUnknown(pairs, ["id"]);
    const job = context.registry.get(pairs.id);
    if (job === undefined) throw new LexError("NOT_FOUND");
    return { lines: [renderInspect(job)], stop: false };
  }
  throw new LexError("UNKNOWN_CMD");
}

function safeHandle(text, context) {
  try {
    return dispatch(tokenize(text), context);
  } catch (error) {
    if (error instanceof LexError || error instanceof DomainError) {
      return { lines: ["ERR " + error.code], stop: false };
    }
    throw error;
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const context = { registry: registry, journal: journal };
  context.engine = createEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  const rows = input.split("\n");
  let index = 0;
  while (index < rows.length) {
    const text = rows[index].trim();
    index += 1;
    if (text === "") continue;
    const result = safeHandle(text, context);
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
