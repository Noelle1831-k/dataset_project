"use strict";

// Command table, branch router and stdin -> stdout CLI loop.

const fs = require("fs");

const lexer = require("./lexer");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const STOP_WORDS = ["EXIT", "QUIT"];

function dispatch(engine, repo, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (STOP_WORDS.includes(command)) {
    if (args.length > 0) throw new lexer.LexError(lexer.ERR_SYNTAX, command);
    return { ok: true, lines: [], stop: true };
  }
  if (command === "REGISTER") return { ok: true, lines: engine.register(args), stop: false };
  if (command === "UPDATE") return { ok: true, lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { ok: true, lines: engine.remove(args), stop: false };
  if (command === "ROLLBACK") return { ok: true, lines: engine.rollback(args), stop: false };
  if (command === "FILTER") return { ok: true, lines: search.renderFilter(repo, args), stop: false };
  if (command === "LEADERBOARD") return { ok: true, lines: search.renderLeaderboard(repo, args), stop: false };
  if (command === "REPORT") {
    if (args.length > 0) throw new lexer.LexError(lexer.ERR_SYNTAX, command);
    return { ok: true, lines: metrics.renderReport(repo), stop: false };
  }
  throw new lexer.LexError(lexer.ERR_SYNTAX, command);
}

function run(text) {
  const repo = registry.createRegistry();
  const journalLog = journal.createJournal();
  const engine = ops.createOperationEngine(repo, journalLog);
  const rawLines = text.split(/\r\n|\r|\n/);
  let stopped = false;
  for (const raw of rawLines) {
    if (stopped) break;
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) continue;
    try {
      if (tokens.length > lexer.MAX_TOKENS) {
        throw new lexer.LexError(lexer.ERR_SYNTAX, "tokens");
      }
      const result = dispatch(engine, repo, tokens);
      for (const line of result.lines) process.stdout.write(line + "\n");
      if (result.stop) stopped = true;
    } catch (err) {
      const code = err instanceof lexer.LexError ? err.code : lexer.ERR_SYNTAX;
      process.stdout.write(code + "\n");
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { run, main, dispatch };
