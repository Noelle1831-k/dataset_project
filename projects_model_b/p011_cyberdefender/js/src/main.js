"use strict";

const fs = require("fs");
const { ProtocolError, parsePairs, parseSource, parseUint, tokenize } = require("./lexer");
const { parseStatus } = require("./domain");
const { computeReport, formatRank, formatRecord, formatReport } = require("./metrics");
const { createEngine } = require("./ops");
const { filterRecords, topOpen } = require("./search");

const FILTER_KEYS = ["status", "min_severity", "min_confidence", "source", "limit"];

function decodeFilterStatus(token) {
  if (token.toUpperCase() === "ANY") {
    return "ANY";
  }
  try {
    return parseStatus(token);
  } catch (err) {
    throw new ProtocolError("ARG");
  }
}

function handleFilter(engine, args) {
  const pairs = parsePairs(args, FILTER_KEYS);
  const status = pairs.status === undefined ? "ANY" : decodeFilterStatus(pairs.status);
  const minSeverity = pairs.min_severity === undefined ? 1 : parseUint(pairs.min_severity, 1, 5);
  const minConfidence = pairs.min_confidence === undefined
    ? 0
    : parseUint(pairs.min_confidence, 0, 10000);
  const source = pairs.source === undefined ? undefined : parseSource(pairs.source);
  const limit = pairs.limit === undefined ? 200 : parseUint(pairs.limit, 1, 200);
  const hits = filterRecords(engine.registry.snapshot(), {
    status: status,
    minSeverity: minSeverity,
    minConfidence: minConfidence,
    source: source,
    limit: limit
  });
  const lines = ["OK FILTER count=" + hits.length];
  for (const item of hits) {
    lines.push("THREAT " + formatRecord(item));
  }
  return lines;
}

function handleLeaderboard(engine, args) {
  if (args.length > 1) {
    throw new ProtocolError("SYNTAX");
  }
  const count = args.length === 0 ? 3 : parseUint(args[0], 1, 50);
  const ranked = topOpen(engine.registry.snapshot(), count);
  const lines = ["OK LEADERBOARD count=" + ranked.length];
  let rank = 0;
  for (const item of ranked) {
    rank += 1;
    lines.push(formatRank(rank, item));
  }
  return lines;
}

function handleReport(engine, args) {
  if (args.length > 0) {
    throw new ProtocolError("SYNTAX");
  }
  return [formatReport(computeReport(engine.registry.snapshot()))];
}

function dispatch(engine, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "REGISTER") {
    return { lines: engine.handleRegister(args), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.handleUpdate(args), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.handleRemove(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.handleRollback(args), stop: false };
  }
  if (command === "FILTER") {
    return { lines: handleFilter(engine, args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: handleLeaderboard(engine, args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(engine, args), stop: false };
  }
  throw new ProtocolError("SYNTAX");
}

function run(text) {
  const engine = createEngine();
  const output = [];
  const inputLines = text.split(/\r?\n/);
  for (const raw of inputLines) {
    let tokens;
    try {
      tokens = tokenize(raw);
    } catch (err) {
      output.push("ERR " + err.code);
      continue;
    }
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length > 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    try {
      const result = dispatch(engine, tokens);
      for (const line of result.lines) {
        output.push(line);
      }
      if (result.stop) {
        break;
      }
    } catch (err) {
      output.push("ERR " + (err instanceof ProtocolError ? err.code : "ARG"));
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  for (const line of lines) {
    process.stdout.write(line + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { run, dispatch };
