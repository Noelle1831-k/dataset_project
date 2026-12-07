"use strict";

const fs = require("fs");

const { MAX_LEVEL, MAX_STRUCTURES } = require("./domain");
const { intArg, parseCommand } = require("./lexer");
const { formatHeader, formatRow, summarize } = require("./metrics");
const { createEngine } = require("./ops");
const { filterStructures, resolveKind, sortStructures, topK, validSort } = require("./search");

const REPORT_KEYS = ["type", "minlevel", "sort", "top"];

function handleReport(engine, pairs) {
  const extra = Object.keys(pairs).filter((key) => !REPORT_KEYS.includes(key));
  if (extra.length > 0) {
    console.log("ERR BAD_ARG");
    return "BAD_ARG";
  }
  if (!engine.realm.initialized) {
    console.log("ERR NO_KINGDOM");
    return "NO_KINGDOM";
  }
  const [kind, kindErr] = resolveKind(pairs.type);
  if (kindErr) {
    console.log("ERR " + kindErr);
    return kindErr;
  }
  const [minlevel, levelErr] = intArg(pairs, "minlevel", 1, false);
  if (levelErr || minlevel < 1 || minlevel > MAX_LEVEL) {
    console.log("ERR BAD_VALUE");
    return "BAD_VALUE";
  }
  const mode = pairs.sort === undefined ? "score" : pairs.sort;
  if (!validSort(mode)) {
    console.log("ERR BAD_ARG");
    return "BAD_ARG";
  }
  const [limit, limitErr] = intArg(pairs, "top", null, false);
  if (limitErr || (limit !== null && (limit < 1 || limit > MAX_STRUCTURES))) {
    console.log("ERR BAD_VALUE");
    return "BAD_VALUE";
  }
  const matched = filterStructures(engine.realm.structures, kind, minlevel);
  const ordered = topK(sortStructures(matched, mode), limit);
  const summary = summarize(matched);
  console.log(formatHeader(summary, ordered.length));
  for (let index = 0; index < ordered.length; index += 1) {
    console.log(formatRow(ordered[index]));
  }
  return "OK";
}

function dispatch(engine, verb, pairs) {
  if (verb === "INIT") {
    return engine.init(pairs);
  }
  if (verb === "BUILD") {
    return engine.build(pairs);
  }
  if (verb === "UPGRADE") {
    return engine.upgrade(pairs);
  }
  if (verb === "TICK") {
    return engine.tick(pairs);
  }
  if (verb === "DIPLOMACY") {
    return engine.diplomacy(pairs);
  }
  if (verb === "MARCH") {
    return engine.march(pairs);
  }
  if (verb === "REPORT") {
    return handleReport(engine, pairs);
  }
  if (verb === "ROLLBACK") {
    return engine.rollback(pairs);
  }
  console.log("ERR UNKNOWN_CMD");
  return "UNKNOWN_CMD";
}

function run(text) {
  const engine = createEngine();
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].trim();
    if (!line) {
      continue;
    }
    const parsed = parseCommand(line);
    if (parsed.error) {
      console.log("ERR " + parsed.error);
      continue;
    }
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
      if (Object.keys(parsed.pairs).length > 0) {
        console.log("ERR BAD_ARG");
        continue;
      }
      return 0;
    }
    dispatch(engine, parsed.verb, parsed.pairs);
  }
  return 0;
}

const input = fs.readFileSync(0, "utf8");
process.exitCode = run(input);
