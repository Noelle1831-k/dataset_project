"use strict";

const fs = require("fs");
const { boundedInt, decodeCommand, splitKv, validAtom } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { renderFiltered, renderLeaderboard } = require("./search");

function has(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function route(engine, command, tokens) {
  if (command === "REGISTER") return engine.operations.register(tokens);
  if (command === "LOG") return engine.operations.log(tokens);
  if (command === "UPDATE") return engine.operations.update(tokens);
  if (command === "REMOVE") return engine.operations.remove(tokens);
  if (command === "ROLLBACK") return engine.operations.rollback(tokens);
  if (command === "FILTER") {
    const kv = splitKv(tokens);
    if (kv === null) return ["ERR SYNTAX"];
    const allowed = ["sport", "level", "min", "sort"];
    if (!Object.keys(kv).every((key) => allowed.includes(key))) return ["ERR SYNTAX"];
    let sport;
    if (has(kv, "sport")) {
      if (!validAtom(kv.sport)) return ["ERR ARG"];
      sport = kv.sport;
    }
    let level;
    if (has(kv, "level")) {
      level = boundedInt(kv.level, 1, 5);
      if (level === undefined) return ["ERR ARG"];
    }
    let minimum;
    if (has(kv, "min")) {
      minimum = boundedInt(kv.min, 0, 10000);
      if (minimum === undefined) return ["ERR ARG"];
    }
    const order = has(kv, "sort") ? kv.sort : "mastery";
    if (!["mastery", "id", "reps"].includes(order)) return ["ERR ARG"];
    return renderFiltered(engine.registry.all(), { sport, level, minimum, order });
  }
  if (command === "LEADERBOARD") {
    let limit = 5;
    if (tokens.length > 0) {
      const kv = splitKv(tokens);
      if (kv === null || !sameSingle(kv, "k")) return ["ERR SYNTAX"];
      limit = boundedInt(kv.k, 1, 100);
      if (limit === undefined) return ["ERR ARG"];
    }
    return renderLeaderboard(engine.registry.all(), limit);
  }
  return ["ERR COMMAND"];
}

function sameSingle(object, key) {
  const keys = Object.keys(object);
  return keys.length === 1 && keys[0] === key;
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = { registry, journal, operations: createOperations(registry, journal) };
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (!line) continue;
    const parsed = decodeCommand(line);
    if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
    const result = route(engine, parsed.command, parsed.args);
    for (const item of result) output.push(item);
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
