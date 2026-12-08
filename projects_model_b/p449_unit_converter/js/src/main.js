"use strict";

const fs = require("fs");
const {
  ProtocolError, decodeName, decodeInt, parsePairs, requireKeys,
} = require("./lexer");
const { DEFAULT_K } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterRecords, leaderboard } = require("./search");
const { statsLine, recordLine, rankLines } = require("./metrics");

function handleCommand(tokens, engine, repository, journal) {
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      throw new ProtocolError("BAD_SYNTAX");
    }
    return { ok: true, lines: [], stop: true };
  }
  if (command === "DEFINE") {
    return { ok: true, lines: engine.define(tokens.slice(1)), stop: false };
  }
  if (command === "UPDATE") {
    return { ok: true, lines: engine.update(tokens.slice(1)), stop: false };
  }
  if (command === "REMOVE") {
    return { ok: true, lines: engine.remove(tokens.slice(1)), stop: false };
  }
  if (command === "CONVERT") {
    return { ok: true, lines: engine.convert(tokens.slice(1)), stop: false };
  }
  if (command === "FILTER") {
    const pairs = parsePairs(tokens.slice(1), ["category", "from"]);
    requireKeys(pairs, ["category"], ["from"]);
    const category = decodeName(pairs.category);
    const source = Object.prototype.hasOwnProperty.call(pairs, "from")
      ? decodeName(pairs.from) : undefined;
    const matches = filterRecords(repository, category, source);
    return {
      ok: true,
      lines: [statsLine(matches), ...matches.map(recordLine)],
      stop: false,
    };
  }
  if (command === "LEADERBOARD") {
    const pairs = parsePairs(tokens.slice(1), ["category", "k"]);
    requireKeys(pairs, ["category"], ["k"]);
    const category = decodeName(pairs.category);
    const k = Object.prototype.hasOwnProperty.call(pairs, "k")
      ? decodeInt(pairs.k) : DEFAULT_K;
    if (k < 1 || k > 100) {
      throw new ProtocolError("BAD_INT");
    }
    return {
      ok: true,
      lines: rankLines(leaderboard(repository, category, k)),
      stop: false,
    };
  }
  if (command === "ROLLBACK") {
    const pairs = parsePairs(tokens.slice(1), ["steps"]);
    requireKeys(pairs, ["steps"]);
    const steps = decodeInt(pairs.steps);
    if (steps < 1) {
      throw new ProtocolError("NO_HISTORY");
    }
    const result = journal.rollback(repository, steps);
    return {
      ok: true,
      lines: ["OK ROLLBACK steps=" + result.steps + " records=" +
        result.records + " seq=" + result.seq],
      stop: false,
    };
  }
  throw new ProtocolError("UNKNOWN_COMMAND");
}

function execute(tokens, context) {
  try {
    return handleCommand(tokens, context.engine, context.repository,
      context.journal);
  } catch (error) {
    const code = error && typeof error.code === "string"
      ? error.code : "BAD_SYNTAX";
    return { ok: false, lines: ["ERR " + code], stop: false };
  }
}

function run(text) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  const context = { repository, journal, engine };
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const result = execute(line.split(/\s+/), context);
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

module.exports = { handleCommand, execute, run };
