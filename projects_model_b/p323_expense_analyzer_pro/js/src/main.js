"use strict";
// Table-driven router and stdin -> stdout protocol loop.
const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine, policyLines } = require("./ops");
const { filterRecords, rankCategories, scanDays } = require("./search");
const metrics = require("./metrics");

const SCOPE_SPEC = {
  category: { field: "category", kind: "category" },
  day_min: { field: "dayMin", kind: "int", low: 1, high: 31, code: "BAD_DAY" },
  day_max: { field: "dayMax", kind: "int", low: 1, high: 31, code: "BAD_DAY" },
  min_cents: { field: "minCents", kind: "int", low: 0, high: domain.AMOUNT_MAX, code: "BAD_AMOUNT" },
  max_cents: { field: "maxCents", kind: "int", low: 0, high: domain.AMOUNT_MAX, code: "BAD_AMOUNT" },
  horizon: { field: "horizon", kind: "int", low: 1, high: 365, code: "BAD_NUMBER" }
};

function parseScope(args) {
  const scope = domain.defaultScope();
  const seen = new Set();
  for (const token of args) {
    const [key, value] = lexer.decodePair(token);
    if (seen.has(key) || !Object.prototype.hasOwnProperty.call(SCOPE_SPEC, key)) {
      throw new lexer.TokenError("BAD_KEY");
    }
    seen.add(key);
    const spec = SCOPE_SPEC[key];
    if (spec.kind === "category") scope.category = lexer.decodeCategory(value);
    else scope[spec.field] = lexer.decodeInt(value, spec.low, spec.high, spec.code);
  }
  if (scope.dayMin > scope.dayMax || scope.minCents > scope.maxCents) {
    throw new lexer.TokenError("BAD_RANGE");
  }
  return scope;
}

function buildReport(registry, scope) {
  const rows = filterRecords(registry, scope);
  const summary = metrics.summarize(rows);
  const names = scope.category === undefined ? registry.categories() : [scope.category];
  const blocks = [];
  let budgetTotal = 0;
  let spentTotal = 0;
  for (const name of names) {
    let spent = 0;
    for (const rec of rows) {
      if (rec.category === name) spent += rec.cents;
    }
    const budget = registry.budgetOf(name);
    budgetTotal += budget;
    spentTotal += spent;
    for (const line of policyLines(name, spent, budget)) blocks.push(line);
  }
  const basis = scanDays(rows);
  const projected = basis === 0 ? 0 : Math.floor((summary.total * scope.horizon) / basis);
  const rollup = { spend: spentTotal, budget: budgetTotal,
    remaining: Math.max(0, budgetTotal - spentTotal),
    util: budgetTotal <= 0 ? 0 : Math.floor((spentTotal * 10000) / budgetTotal) };
  return metrics.renderReport(scope, summary, blocks, names.length, rollup, basis, projected);
}

function dispatch(verb, tokens, engine, registry) {
  if (verb === "REGISTER") return engine.register(tokens);
  if (verb === "UPDATE") return engine.update(tokens);
  if (verb === "REMOVE") return engine.remove(tokens);
  if (verb === "BUDGET") return engine.budget(tokens);
  if (verb === "ROLLBACK") return engine.rollback(tokens);
  if (verb === "REPORT") return buildReport(registry, parseScope(tokens.slice(1)));
  lexer.expectArity(tokens, 2);
  const k = lexer.decodeInt(tokens[1], 1, domain.K_MAX, "BAD_RANGE");
  const ranked = rankCategories(registry, k);
  return metrics.renderLeaderboard(ranked.rows, k, ranked.total, ranked.categories);
}

function handle(tokens, engine, registry) {
  const verb = lexer.parseVerb(tokens);
  if (verb === "EXIT" || verb === "QUIT") return { ok: true, lines: [], stop: true };
  return { ok: true, lines: dispatch(verb, tokens, engine, registry), stop: false };
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const out = [];
  for (const raw of text.split(/\r?\n/)) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0 || tokens[0].startsWith("#")) continue;
    let result;
    try {
      result = handle(tokens, engine, registry);
    } catch (err) {
      out.push("ERR " + (err.code !== undefined ? err.code : "INTERNAL"));
      continue;
    }
    for (const line of result.lines) out.push(line);
    if (result.stop) break;
  }
  if (out.length > 0) process.stdout.write(out.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { parseScope, buildReport, dispatch, handle, run };
