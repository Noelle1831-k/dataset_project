"use strict";

const fs = require("fs");
const L = require("./lexer");
const { createEngine } = require("./ops");
const { runFilter, runBoard } = require("./search");
const { evaluateMetrics } = require("./metrics");

const EXIT_WORDS = ["EXIT", "QUIT"];
const COMMANDS = ["REGISTER", "DUEL", "ACT", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT"];

function handleCommand(engine, command, pairs) {
  if (command === "REGISTER") return { ok: true, lines: engine.register(pairs), stop: false };
  if (command === "DUEL") return { ok: true, lines: engine.duel(pairs), stop: false };
  if (command === "ACT") return { ok: true, lines: engine.act(pairs), stop: false };
  if (command === "ROLLBACK") return { ok: true, lines: engine.rollback(pairs), stop: false };
  if (command === "FILTER") return { ok: true, lines: runFilter(engine.registry, pairs), stop: false };
  if (command === "LEADERBOARD") return { ok: true, lines: runBoard(engine.registry, pairs), stop: false };
  return { ok: true, lines: evaluateMetrics(engine.registry, pairs), stop: false };
}

function run(input) {
  const engine = createEngine();
  const rows = input.split("\n");
  for (const raw of rows) {
    const line = raw.replace(/\r/g, "").trim();
    if (line.length === 0) continue;
    let output;
    try {
      const tokens = L.tokenize(line);
      const command = tokens[0].toUpperCase();
      if (EXIT_WORDS.includes(command)) break;
      if (!COMMANDS.includes(command)) {
        output = ["ERR SYNTAX"];
      } else {
        output = handleCommand(engine, command, L.parsePairs(tokens.slice(1))).lines;
      }
    } catch (error) {
      output = ["ERR " + (error instanceof L.LexError ? error.code : "ARG")];
    }
    for (const row of output) {
      process.stdout.write(row + "\n");
    }
  }
}

run(fs.readFileSync(0, "utf8"));
