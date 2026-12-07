"use strict";

const fs = require("fs");
const { DomainError } = require("./domain");
const { createJournal } = require("./journal");
const { tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

const COMMANDS = {
  ADD: [7, "applyAdd"], UPDATE: [5, "applyUpdate"], PROFILE: [6, "applyProfile"],
  GEN: [3, "applyGen"], FILTER: [3, "applyFilter"], LOG: [5, "applyLog"],
  REPORT: [2, "applyReport"], LEADERBOARD: [2, "applyLeaderboard"],
  ROLLBACK: [2, "applyRollback"]
};

const STOP_WORDS = ["EXIT", "QUIT"];

function resolveCommand(verb) {
  return COMMANDS[verb];
}

function handleLine(engine, tokens) {
  const verb = tokens[0].toUpperCase();
  const spec = resolveCommand(verb);
  if (spec === undefined) return { ok: false, lines: ["ERR UNKNOWN"], stop: false };
  if (tokens.length !== spec[0]) return { ok: false, lines: ["ERR SYNTAX"], stop: false };
  try {
    const lines = engine[spec[1]](tokens.slice(1));
    return { ok: true, lines, stop: false };
  } catch (err) {
    const code = err instanceof DomainError ? err.code : "SYNTAX";
    return { ok: false, lines: ["ERR " + code], stop: false };
  }
}

function runStream(text, emit) {
  const registry = createRegistry();
  const engine = createEngine(registry, createJournal(registry));
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const tokens = tokenize(lines[index]);
    index += 1;
    if (tokens.length === 0) continue;
    if (STOP_WORDS.indexOf(tokens[0].toUpperCase()) >= 0) break;
    const result = handleLine(engine, tokens);
    result.lines.forEach((line) => emit(line));
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const written = [];
  runStream(input, (line) => written.push(line));
  if (written.length > 0) process.stdout.write(written.join("\n") + "\n");
  process.exitCode = 0;
}

if (require.main === module) main();

module.exports = { runStream, handleLine, COMMANDS };
