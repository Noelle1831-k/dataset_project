"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const search = require("./search");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { LexError } = lexer;

const EXIT_WORDS = ["EXIT", "QUIT"];
const SCHEMAS = {
  DEFINE: ["id", "type", "angle"],
  STOP: ["id", "at", "color", "alpha"],
  UPDATE: ["id", "type", "angle", "opacity"],
  REMOVE: ["id"],
  SAMPLE: ["id", "at"],
  ROLLBACK: ["n"],
};

function buildRouter(engine) {
  /** Map command keywords to bound engine handlers. */
  return {
    DEFINE: engine.define,
    STOP: engine.stop,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    SAMPLE: engine.sample,
    ROLLBACK: engine.rollback,
  };
}

function handleLine(state, keyword, tokens) {
  /** Route one tokenized line into a structured { ok, lines, stop } result. */
  if (EXIT_WORDS.includes(keyword)) {
    return { ok: true, lines: [], stop: true };
  }
  try {
    if (keyword === "FILTER") {
      const fields = lexer.parseFields(tokens, search.FILTER_KEYS);
      const query = search.createQuery(fields);
      const rows = search.apply(state.registry, query);
      const lines = query.mode === "stats" ? [metrics.renderStats(rows)] : metrics.renderRows(rows);
      return { ok: true, lines: lines, stop: false };
    }
    const handler = state.router[keyword];
    if (handler === undefined) throw new LexError("BAD_CMD");
    const fields = lexer.parseFields(tokens, SCHEMAS[keyword]);
    return { ok: true, lines: [handler(fields)], stop: false };
  } catch (error) {
    const code = error instanceof LexError ? error.code : "BAD_ARG";
    return { ok: false, lines: ["ERR " + code], stop: false };
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = ops.createEngine(registry, journal);
  const state = { registry: registry, router: buildRouter(engine) };
  for (const raw of text.split("\n")) {
    const scanned = lexer.splitLine(raw);
    if (scanned.keyword === "") continue;
    const result = handleLine(state, scanned.keyword, scanned.tokens);
    for (const line of result.lines) console.log(line);
    if (result.stop) break;
  }
  return 0;
}

process.exitCode = main();
