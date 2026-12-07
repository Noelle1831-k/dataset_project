"use strict";

const fs = require("fs");

const { describeItem, itemTotal } = require("./domain");
const { decodeId, hasKey, parsePairs, protocolError, requireKeys, tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { evaluateMetrics, renderReport } = require("./metrics");
const { buildLeaderboard, parseFilter, parseLeaderboard, renderFilter, selectItems } = require("./search");

function handleFilter(engine, pairs) {
  const chosen = selectItems(engine.registry, parseFilter(pairs), engine.getClock());
  return renderFilter(chosen, engine.getClock());
}

function handleLeaderboard(engine, pairs) {
  const { rank, sortKey } = parseLeaderboard(pairs);
  return buildLeaderboard(engine.registry, rank, sortKey);
}

function handleReport(engine, pairs) {
  if (Object.keys(pairs).length > 0) {
    throw protocolError("SYNTAX");
  }
  const summary = evaluateMetrics(engine.registry.ordered(), engine.getClock());
  if (summary === null) {
    throw protocolError("EMPTY");
  }
  return [renderReport(summary)];
}

function handleInspect(engine, pairs) {
  requireKeys(pairs, ["id"]);
  for (const key of Object.keys(pairs)) {
    if (key !== "id") {
      throw protocolError("BAD_ARG");
    }
  }
  const id = decodeId(pairs.id);
  const item = engine.registry.get(id);
  if (item === undefined) {
    throw protocolError("NOT_FOUND");
  }
  return ["OK INSPECT " + describeItem(item, engine.getClock()) + " total=" + itemTotal(item)];
}

function buildRouter(engine) {
  const table = new Map();
  table.set("REGISTER", (pairs) => engine.register(pairs));
  table.set("UPDATE", (pairs) => engine.update(pairs));
  table.set("REMOVE", (pairs) => engine.remove(pairs));
  table.set("TICK", (pairs) => engine.tick(pairs));
  table.set("ROLLBACK", (pairs) => engine.rollback(pairs));
  table.set("FILTER", (pairs) => handleFilter(engine, pairs));
  table.set("LEADERBOARD", (pairs) => handleLeaderboard(engine, pairs));
  table.set("REPORT", (pairs) => handleReport(engine, pairs));
  table.set("INSPECT", (pairs) => handleInspect(engine, pairs));
  return table;
}

function runStream(text) {
  const engine = createEngine();
  const table = buildRouter(engine);
  const output = [];
  for (const raw of text.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens === null) {
      continue;
    }
    const word = tokens[0].toUpperCase();
    if (word === "EXIT" || word === "QUIT") {
      break;
    }
    const handler = table.get(word);
    if (handler === undefined) {
      output.push("ERR UNKNOWN_CMD");
      continue;
    }
    try {
      const pairs = parsePairs(tokens.slice(1));
      const rendered = handler(pairs);
      for (const line of rendered) {
        output.push(line);
      }
    } catch (failure) {
      const code = failure && failure.code ? failure.code : "INTERNAL";
      output.push("ERR " + code);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = runStream(text);
  process.stdout.write(lines.length > 0 ? lines.join("\n") + "\n" : "");
  return 0;
}

process.exitCode = main();
