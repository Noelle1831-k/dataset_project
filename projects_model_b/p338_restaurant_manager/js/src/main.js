"use strict";
const fs = require("fs");
const { tokenize, parsePairs, onlyKeys, bounded, LexError } = require("./lexer");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const metrics = require("./metrics");

function report(engine, tokens) {
  const game = engine.game;
  if (tokens.length === 1) return metrics.renderSummary(game);
  const mode = tokens[1].toUpperCase();
  if (mode === "TOP") {
    const pairs = parsePairs(tokens.slice(2));
    onlyKeys(pairs, ["n", "key"]);
    const key = pairs.key || "";
    const limit = bounded(pairs, "n", 1, 10);
    return metrics.renderTop(game.menu, key, limit);
  }
  if (mode === "FILTER") {
    const pairs = parsePairs(tokens.slice(2));
    onlyKeys(pairs, ["kind", "min", "max"]);
    const kind = pairs.kind || "";
    let low;
    let high;
    if (kind === "menu") {
      low = bounded(pairs, "min", 0, 1000);
      high = bounded(pairs, "max", 0, 1000);
    } else if (kind === "staff") {
      low = bounded(pairs, "min", 0, 100);
      high = bounded(pairs, "max", 0, 100);
    } else throw new LexError("BAD_ARG");
    return metrics.renderFilter(game, kind, low, high);
  }
  throw new LexError("BAD_ARG");
}

function execute(text) {
  const engine = createEngine();
  const journal = createJournal();
  const lines = [];
  for (const raw of text.split(/\r?\n/)) {
    if (!raw.trim()) continue;
    try {
      const tokens = tokenize(raw);
      if (!tokens.length) continue;
      const command = tokens[0].toUpperCase();
      if (command === "EXIT" || command === "QUIT") break;
      const line = command === "REPORT"
        ? report(engine, tokens)
        : engine.handle(tokens, journal);
      if (line) lines.push(line);
    } catch (error) {
      lines.push(`ERR ${error instanceof LexError ? error.code : "SYNTAX"}`);
    }
  }
  return lines;
}

const output = execute(fs.readFileSync(0, "utf8"));
process.stdout.write(output.length ? `${output.join("\n")}\n` : "");
