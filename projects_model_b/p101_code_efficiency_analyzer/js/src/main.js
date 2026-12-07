"use strict";

const fs = require("fs");
const { TokenError, splitVerb, parsePairs, decodeInt, requireField } = require("./lexer");
const { LIMITS } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { readSpec, select, leaderboard, readBoardArgs, sortValue } = require("./search");
const {
  computeStats, renderBoardHeader, renderFilterHeader, renderInspect,
  renderRank, renderReport, renderRow,
} = require("./metrics");

const EXIT_VERBS = ["EXIT", "QUIT"];

function guard(handler) {
  try {
    return { ok: true, code: null, lines: handler() };
  } catch (err) {
    const code = err instanceof TokenError ? err.code : "BAD_ARG";
    return { ok: false, code, lines: [] };
  }
}

function handleFilter(fields, registry) {
  const spec = readSpec(fields);
  const kept = select(registry.records(), spec);
  const lines = [renderFilterHeader(kept.length)];
  for (const record of kept) lines.push(renderRow(record));
  return lines;
}

function handleBoard(fields, registry) {
  const { top, metric } = readBoardArgs(fields);
  const ranked = leaderboard(registry.records(), metric, top);
  const lines = [renderBoardHeader(ranked.length, metric)];
  let position = 0;
  while (position < ranked.length) {
    const record = ranked[position];
    lines.push(renderRank(position + 1, record, metric, sortValue(record, metric)));
    position += 1;
  }
  return lines;
}

function handleReport(fields, registry) {
  for (const key of Object.keys(fields)) {
    if (key !== "id") throw new TokenError("BAD_ARG");
  }
  const rid = decodeInt(requireField(fields, "id"), LIMITS.id[0], LIMITS.id[1]);
  const record = registry.get(rid);
  if (record === null) throw new TokenError("NOT_FOUND");
  return [renderReport(record)];
}

function handleInspect(fields, registry, journal) {
  if (Object.keys(fields).length > 0) throw new TokenError("BAD_ARG");
  return [renderInspect(computeStats(registry.records()), registry, journal)];
}

function dispatch(verb, fields, engine, registry, journal) {
  if (verb === "REGISTER") return engine.register(fields);
  if (verb === "UPDATE") return engine.update(fields);
  if (verb === "REMOVE") return engine.remove(fields);
  if (verb === "ROLLBACK") return engine.rollback(fields);
  if (verb === "FILTER") return guard(() => handleFilter(fields, registry));
  if (verb === "LEADERBOARD") return guard(() => handleBoard(fields, registry));
  if (verb === "REPORT") return guard(() => handleReport(fields, registry));
  if (verb === "INSPECT") return guard(() => handleInspect(fields, registry, journal));
  return { ok: false, code: "UNKNOWN", lines: [] };
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const line = lines[index];
    index += 1;
    if (!line.trim()) continue;
    let parsed;
    try {
      parsed = splitVerb(line);
    } catch (err) {
      output.push("ERR " + (err instanceof TokenError ? err.code : "SYNTAX"));
      continue;
    }
    if (EXIT_VERBS.includes(parsed.verb)) break;
    let result;
    try {
      result = dispatch(parsed.verb, parsePairs(parsed.tokens), engine, registry, journal);
    } catch (err) {
      result = { ok: false, code: err instanceof TokenError ? err.code : "BAD_ARG", lines: [] };
    }
    if (!result.ok) {
      output.push("ERR " + result.code);
    } else {
      for (const rendered of result.lines) output.push(rendered);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
}

if (require.main === module) main();

module.exports = { run, dispatch, handleFilter, handleBoard };
