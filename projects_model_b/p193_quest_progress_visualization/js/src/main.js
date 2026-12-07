"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const { LexError, tokenize, parseInteger, parseQuestId, parseTargets, parseFilters } = require("./lexer");
const { createEngine } = require("./ops");
const { filterQuests, buildLeaderboard } = require("./search");
const { renderReport } = require("./metrics");

function dispatch(engine, command, args) {
  if (command === "REGISTER") {
    if (args.length !== 3) throw new LexError("SYNTAX");
    return engine.register(parseQuestId(args[0]), parseInteger(args[1], 0, 100000), parseTargets(args[2]));
  }
  if (command === "ADVANCE") {
    if (args.length !== 3) throw new LexError("SYNTAX");
    return engine.advance(parseQuestId(args[0]), parseInteger(args[1], 1, 4), parseInteger(args[2], 1, 1000));
  }
  if (command === "COMPLETE") {
    if (args.length !== 1) throw new LexError("SYNTAX");
    return engine.complete(parseQuestId(args[0]));
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) throw new LexError("SYNTAX");
    return engine.rollback(parseInteger(args[0], 1, 100));
  }
  if (command === "FILTER") {
    if (args.length < 1) throw new LexError("SYNTAX");
    if (engine.registry.isEmpty()) throw new DomainError("EMPTY");
    return filterQuests(engine.registry.allQuests(), parseFilters(args));
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) throw new LexError("SYNTAX");
    const count = parseInteger(args[0], 1, 10);
    if (engine.registry.isEmpty()) throw new DomainError("EMPTY");
    return buildLeaderboard(engine.registry.allQuests(), count);
  }
  if (command === "REPORT") {
    if (args.length !== 0) throw new LexError("SYNTAX");
    if (engine.registry.isEmpty()) throw new DomainError("EMPTY");
    return renderReport(engine.registry.allQuests(), engine.xp);
  }
  throw new LexError("COMMAND");
}

function runStream(lines) {
  const engine = createEngine();
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (line.length === 0) continue;
    const tokens = tokenize(line);
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length !== 1) {
        process.stdout.write("ERR SYNTAX\n");
        continue;
      }
      break;
    }
    try {
      const output = dispatch(engine, command, tokens.slice(1));
      for (const item of output) process.stdout.write(item + "\n");
    } catch (error) {
      process.stdout.write(`ERR ${error.code || "STATE"}\n`);
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runStream(input.split(/\r?\n/));
  return 0;
}

if (require.main === module) main();
module.exports = { dispatch, runStream, main };
