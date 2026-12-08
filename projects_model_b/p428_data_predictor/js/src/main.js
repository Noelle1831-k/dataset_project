"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const ops = require("./ops");
const registry = require("./registry");
const journal = require("./journal");

const DATASET_KEYS = ["id", "target", "k"];
const ADD_KEYS = ["id", "row", "label"];
const ID_KEYS = ["id"];
const PREDICT_KEYS = ["id", "row"];

function badSyntax() {
  return { ok: false, lines: ["ERR SYNTAX"], stop: false };
}

function badArg() {
  return { ok: false, lines: ["ERR BAD_ARG"], stop: false };
}

function handleLine(line, engine) {
  const tokens = lexer.tokenize(line);
  if (tokens.length === 0) return { ok: true, lines: [], stop: false };
  const verb = lexer.commandOf(tokens);
  if (verb === "EXIT" || verb === "QUIT") return { ok: true, lines: [], stop: true };
  const raw = lexer.parsePairs(tokens.slice(1));
  if (raw === null) return badSyntax();
  const args = lexer.pairMap(raw);

  if (verb === "DATASET") {
    if (!lexer.expectKeys(args, DATASET_KEYS) || raw.length !== DATASET_KEYS.length) return badSyntax();
    const ident = lexer.parseId(args.id);
    const target = lexer.parseTarget(args.target);
    const k = lexer.parseIntStrict(args.k, 1, 15);
    return { ok: true, lines: engine.create(ident, target, k), stop: false };
  }
  if (verb === "ADD") {
    if (!lexer.expectKeys(args, ADD_KEYS) || raw.length !== ADD_KEYS.length) return badSyntax();
    const ident = lexer.parseId(args.id);
    const row = lexer.parseRow(args.row);
    const label = lexer.parseIntStrict(args.label, -1000, 1000);
    if (ident === null) return badArg();
    return { ok: true, lines: engine.add(ident, row, label), stop: false };
  }
  if (verb === "TRAIN") {
    if (!lexer.expectKeys(args, ID_KEYS) || raw.length !== 1) return badSyntax();
    const ident = lexer.parseId(args.id);
    if (ident === null) return badArg();
    return { ok: true, lines: engine.train(ident), stop: false };
  }
  if (verb === "PREDICT") {
    if (!lexer.expectKeys(args, PREDICT_KEYS) || raw.length !== 2) return badSyntax();
    const ident = lexer.parseId(args.id);
    const row = lexer.parseRow(args.row);
    if (ident === null) return badArg();
    return { ok: true, lines: engine.predict(ident, row), stop: false };
  }
  if (verb === "EVAL") {
    if (!lexer.expectKeys(args, ID_KEYS) || raw.length !== 1) return badSyntax();
    const ident = lexer.parseId(args.id);
    if (ident === null) return badArg();
    return { ok: true, lines: engine.evaluate(ident), stop: false };
  }
  if (verb === "UNDO") {
    if (!lexer.expectKeys(args, ID_KEYS) || raw.length !== 1) return badSyntax();
    const ident = lexer.parseId(args.id);
    if (ident === null) return badArg();
    return { ok: true, lines: engine.undo(ident), stop: false };
  }
  if (verb === "REPORT") {
    if (raw.length !== 0) return badSyntax();
    return { ok: true, lines: engine.report(), stop: false };
  }
  return badSyntax();
}

function run(text) {
  const registryStore = registry.createRegistry();
  const journalStore = journal.createJournal();
  const engine = ops.createOperations(registryStore, journalStore);
  const output = [];
  for (const rawLine of text.split("\n")) {
    const line = rawLine.trim();
    if (line.length === 0) continue;
    const result = handleLine(line, engine);
    for (const out of result.lines) output.push(out);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleLine, run, main };
