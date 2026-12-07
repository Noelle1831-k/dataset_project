"use strict";

const fs = require("fs");
const { createLexer, LexError } = require("./lexer");
const { METRIC_NAMES } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { evaluateLeaderboard } = require("./search");
const { evaluateMetrics, formatReport, formatBoardHeader, formatRank } = require("./metrics");

const lexer = createLexer();

function emitError(lines, code) {
  lines.push(`ERR ${code}`);
}

function emitResult(lines, result, command) {
  if (!result.ok) {
    emitError(lines, result.code);
    return;
  }
  if (result.id !== undefined) {
    lines.push(`OK ${command} id=${result.id} version=${result.version}`);
  } else {
    lines.push(`OK ROLLBACK version=${result.version}`);
  }
}

function handleRegister(args, engine, lines) {
  lexer.rejectUnknown(args, ["id", "name", "target", "priority", "days"]);
  lexer.requireKeys(args, ["id", "name", "target", "priority", "days"]);
  const result = engine.register(lexer.parseIdentifier(args.id),
    lexer.parseName(args.name), lexer.parseInteger(args.target, 1, 1440),
    lexer.parseInteger(args.priority, 1, 5), lexer.parseDays(args.days));
  emitResult(lines, result, "REGISTER");
}

function handleLog(args, engine, lines) {
  lexer.rejectUnknown(args, ["id", "slot", "minutes"]);
  lexer.requireKeys(args, ["id", "slot", "minutes"]);
  const result = engine.log(lexer.parseIdentifier(args.id),
    lexer.parseInteger(args.slot, 0, 27), lexer.parseInteger(args.minutes, 0, 1440));
  emitResult(lines, result, "LOG");
}

function handleUpdate(args, engine, lines) {
  lexer.rejectUnknown(args, ["id", "target", "priority", "days"]);
  lexer.requireKeys(args, ["id"]);
  const options = {};
  if (args.target !== undefined) options.target = lexer.parseInteger(args.target, 1, 1440);
  if (args.priority !== undefined) options.priority = lexer.parseInteger(args.priority, 1, 5);
  if (args.days !== undefined) options.daysMask = lexer.parseDays(args.days);
  const result = engine.update(lexer.parseIdentifier(args.id), options);
  emitResult(lines, result, "UPDATE");
}

function handleRemove(args, engine, lines) {
  lexer.rejectUnknown(args, ["id"]);
  lexer.requireKeys(args, ["id"]);
  const result = engine.remove(lexer.parseIdentifier(args.id));
  emitResult(lines, result, "REMOVE");
}

function handleLeaderboard(args, registry, lines) {
  lexer.rejectUnknown(args, ["metric", "limit", "priority", "min"]);
  lexer.requireKeys(args, ["metric", "limit"]);
  if (!METRIC_NAMES.includes(args.metric)) throw new LexError("BAD_VALUE");
  const limit = lexer.parseInteger(args.limit, 1, 10);
  const priority = args.priority === undefined ? undefined
    : lexer.parseInteger(args.priority, 1, 5);
  const minimum = args.min === undefined ? 0 : lexer.parseInteger(args.min, 0, 100000);
  const rows = evaluateLeaderboard(registry.liveRoutines(),
    { metric: args.metric, limit, priority, minimum });
  lines.push(formatBoardHeader(args.metric, rows.length));
  rows.forEach((stats, index) => lines.push(formatRank(index + 1, stats, args.metric)));
}

function handleReport(args, registry, lines) {
  lexer.rejectUnknown(args, ["id"]);
  lexer.requireKeys(args, ["id"]);
  const routine = registry.find(lexer.parseIdentifier(args.id));
  if (routine === null) throw new LexError("NOT_FOUND");
  lines.push(formatReport(evaluateMetrics(routine)));
}

function handleLine(line, registry, engine, lines) {
  if (line.length > 512) {
    emitError(lines, "LINE_TOO_LONG");
    return false;
  }
  const tokens = lexer.tokenizeLine(line);
  if (tokens.length === 0) return false;
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length > 1) {
      emitError(lines, "SYNTAX");
      return false;
    }
    return true;
  }
  if (command === "REGISTER") handleRegister(lexer.decodeArguments(tokens.slice(1)), engine, lines);
  else if (command === "LOG") handleLog(lexer.decodeArguments(tokens.slice(1)), engine, lines);
  else if (command === "UPDATE") handleUpdate(lexer.decodeArguments(tokens.slice(1)), engine, lines);
  else if (command === "REMOVE") handleRemove(lexer.decodeArguments(tokens.slice(1)), engine, lines);
  else if (command === "ROLLBACK") {
    lexer.rejectUnknown(lexer.decodeArguments(tokens.slice(1)), []);
    emitResult(lines, engine.rollback(), "ROLLBACK");
  } else if (command === "LEADERBOARD") {
    handleLeaderboard(lexer.decodeArguments(tokens.slice(1)), registry, lines);
  } else if (command === "REPORT") {
    handleReport(lexer.decodeArguments(tokens.slice(1)), registry, lines);
  } else {
    emitError(lines, "UNKNOWN_COMMAND");
  }
  return false;
}

function main() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const lines = [];
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    try {
      if (handleLine(line, registry, engine, lines)) break;
    } catch (error) {
      if (error instanceof LexError) emitError(lines, error.code);
      else throw error;
    }
  }
  if (lines.length > 0) process.stdout.write(lines.join("\n") + "\n");
  return 0;
}

main();
module.exports = { main, handleLine };
