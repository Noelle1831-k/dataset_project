"use strict";

const fs = require("fs");
const { LexError, checkKeys, parsePairs, splitLine, word } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { filterUsers, rankUsers } = require("./search");
const { calculate, renderReport } = require("./metrics");

function dispatch(engine, command, tokens) {
  const pairs = parsePairs(tokens.slice(1));
  if (command === "REGISTER") return [engine.register(pairs)];
  if (command === "BUDGET") return [engine.budget(pairs)];
  if (command === "SPEND") return [engine.spend(pairs)];
  if (command === "ROLLBACK") return [engine.rollback(pairs)];
  if (command === "FILTER") return filterUsers(engine.registry, pairs);
  if (command === "TOP") return rankUsers(engine.registry, pairs);
  if (command === "REPORT") {
    checkKeys(pairs, ["id"]);
    const uid = word(pairs.id, 1, 12);
    const user = engine.registry.get(uid);
    return [renderReport(uid, calculate(engine.registry, user))];
  }
  throw new LexError("COMMAND");
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const output = [];
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) continue;
    try {
      const tokens = splitLine(line);
      const command = tokens[0].toUpperCase();
      if (command === "EXIT" || command === "QUIT") {
        if (tokens.length !== 1) throw new LexError("ARG");
        break;
      }
      for (const response of dispatch(engine, command, tokens)) {
        output.push(response);
      }
    } catch (error) {
      output.push("ERR " + (error instanceof LexError ? error.code : "ARG"));
    }
  }
  return output.length > 0 ? output.join("\n") + "\n" : "";
}

const input = fs.readFileSync(0, "utf8");
process.stdout.write(run(input));
