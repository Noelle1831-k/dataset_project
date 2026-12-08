"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const search = require("./search");
const metrics = require("./metrics");
const { createOperationEngine } = require("./ops");

const MUTATORS = ["REGISTER", "UPDATE", "REMOVE", "ROLLBACK"];
const STOP_WORDS = ["EXIT", "QUIT"];

function runFilter(engine, pairs) {
  const query = search.parseFilter(pairs);
  const matched = search.applyFilter(engine.registry.allFlows(), query);
  const shown = query.limit === null ? matched : matched.slice(0, query.limit);
  const lines = shown.map((flow) => metrics.renderFlow(flow));
  lines.push("TOTAL matched=" + matched.length + " shown=" + shown.length);
  return lines;
}

function runLeaderboard(engine, pairs) {
  lexer.requireKeys(pairs, ["k"]);
  const limit = lexer.parseDecimal(pairs.k, 1, 100);
  const ranked = search.leaderboard(engine.registry.allFlows(), limit);
  const lines = ranked.map((flow, index) => metrics.renderRank(index + 1, flow));
  lines.push("TOTAL ranked=" + ranked.length);
  return lines;
}

function handleLine(engine, line) {
  const tokens = lexer.splitTokens(line);
  if (tokens.length === 0) {
    return { ok: true, lines: [], stop: false };
  }
  const name = tokens[0].toUpperCase();
  const pairs = lexer.parsePairs(tokens.slice(1));
  if (STOP_WORDS.includes(name)) {
    lexer.requireKeys(pairs, []);
    return { ok: true, lines: [], stop: true };
  }
  if (MUTATORS.includes(name)) {
    const result = engine[name.toLowerCase()](pairs);
    return { ok: true, lines: result.lines, stop: false };
  }
  if (name === "FILTER") {
    return { ok: true, lines: runFilter(engine, pairs), stop: false };
  }
  if (name === "LEADERBOARD") {
    return { ok: true, lines: runLeaderboard(engine, pairs), stop: false };
  }
  if (name === "REPORT") {
    lexer.requireKeys(pairs, []);
    return { ok: true, lines: [metrics.renderReport(metrics.computeStats(engine.registry.allFlows()))],
      stop: false };
  }
  throw new lexer.LexError("UNKNOWN_CMD");
}

function main() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const raw = lines[index].replace(/\r/g, "");
    let result;
    try {
      result = handleLine(engine, raw);
    } catch (error) {
      if (error instanceof lexer.LexError) {
        process.stdout.write("ERR " + error.code + "\n");
        continue;
      }
      throw error;
    }
    for (const text of result.lines) {
      process.stdout.write(text + "\n");
    }
    if (result.stop) {
      return 0;
    }
  }
  return 0;
}

process.exit(main());
