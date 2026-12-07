"use strict";

const fs = require("fs");
const { FIELDS, LIMIT, buildModule, normalizeLang } = require("./domain");
const {
  MAX_INT,
  decodeBounded,
  decodeInt,
  parsePairs,
  splitPair,
  tokenize,
  validId,
} = require("./lexer");
const { evaluateReport, formatRow } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { ORDERS, SORT_KEYS, selectModules } = require("./search");

const REGISTER_KEYS = ["id", "lang", "loc", "comments", "blanks", "deps"];
const UPDATE_KEYS = ["id", "field", "value"];
const FILTER_KEYS = ["lang", "min_loc", "max_loc", "sort", "order", "limit"];

function fail(code) {
  return { code, lines: [] };
}

function pass(line) {
  return { code: null, lines: line.split("\n") };
}

function hasExactKeys(pairs, expected) {
  const keys = Object.keys(pairs);
  if (keys.length !== expected.length) return false;
  return expected.every((key) => pairs[key] !== undefined);
}

function pairsOrError(tokens) {
  for (const token of tokens) {
    if (splitPair(token).key === null) return { pairs: null, code: "SYNTAX" };
  }
  const pairs = parsePairs(tokens);
  return pairs === null ? { pairs: null, code: "ARG" } : { pairs, code: null };
}

function readNumber(pairs, key, fallback) {
  if (pairs[key] === undefined) return { value: fallback, code: null };
  const value = decodeInt(pairs[key]);
  if (value === null) return { value: null, code: "ARG" };
  if (value < 0 || value > LIMIT) return { value: null, code: "RANGE" };
  return { value, code: null };
}

function resolveRegister(engine, tokens) {
  const parsed = pairsOrError(tokens);
  if (parsed.code !== null) return fail(parsed.code);
  const pairs = parsed.pairs;
  if (!hasExactKeys(pairs, REGISTER_KEYS)) return fail("ARG");
  const lang = normalizeLang(pairs.lang);
  if (!validId(pairs.id) || lang === null) return fail("ARG");
  const values = {};
  for (const field of FIELDS) {
    const decoded = readNumber(pairs, field, null);
    if (decoded.code !== null) return fail(decoded.code);
    values[field] = decoded.value;
  }
  const module = buildModule(pairs.id, lang, values);
  if (module === null) return fail("ARG");
  const result = engine.register(module);
  return result.code === null ? pass(result.line) : fail(result.code);
}

function resolveUpdate(engine, tokens) {
  const parsed = pairsOrError(tokens);
  if (parsed.code !== null) return fail(parsed.code);
  const pairs = parsed.pairs;
  if (!hasExactKeys(pairs, UPDATE_KEYS) || !FIELDS.includes(pairs.field)) {
    return fail("ARG");
  }
  if (!validId(pairs.id)) return fail("ARG");
  const decoded = readNumber(pairs, "value", null);
  if (decoded.code !== null) return fail(decoded.code);
  const result = engine.update(pairs.id, pairs.field, decoded.value);
  return result.code === null ? pass(result.line) : fail(result.code);
}

function resolveRemove(engine, tokens) {
  const parsed = pairsOrError(tokens);
  if (parsed.code !== null) return fail(parsed.code);
  if (!hasExactKeys(parsed.pairs, ["id"]) || !validId(parsed.pairs.id)) {
    return fail("ARG");
  }
  const result = engine.remove(parsed.pairs.id);
  return result.code === null ? pass(result.line) : fail(result.code);
}

function resolveRollback(engine, tokens) {
  const parsed = pairsOrError(tokens);
  if (parsed.code !== null) return fail(parsed.code);
  if (!hasExactKeys(parsed.pairs, ["steps"])) return fail("ARG");
  const steps = decodeBounded(parsed.pairs.steps, 1, 1000);
  if (steps === null) {
    return fail(decodeInt(parsed.pairs.steps) === null ? "ARG" : "RANGE");
  }
  const result = engine.rollback(steps);
  return result.code === null ? pass(result.line) : fail(result.code);
}

function resolveFilter(engine, tokens) {
  const parsed = pairsOrError(tokens);
  if (parsed.code !== null) return fail(parsed.code);
  const pairs = parsed.pairs;
  if (Object.keys(pairs).some((key) => !FILTER_KEYS.includes(key))) return fail("ARG");
  const lang = pairs.lang === undefined ? "ANY" : pairs.lang.toUpperCase();
  if (lang !== "ANY" && normalizeLang(lang) === null) return fail("ARG");
  const minimum = readNumber(pairs, "min_loc", 0);
  if (minimum.code !== null) return fail(minimum.code);
  const maximum = readNumber(pairs, "max_loc", MAX_INT);
  if (maximum.code !== null) return fail(maximum.code);
  const limit = readNumber(pairs, "limit", 5);
  if (limit.code !== null) return fail(limit.code);
  if (minimum.value > maximum.value || limit.value > 50) return fail("RANGE");
  const sortKey = pairs.sort === undefined ? "loc" : pairs.sort.toLowerCase();
  const order = pairs.order === undefined ? "desc" : pairs.order.toLowerCase();
  if (!SORT_KEYS.includes(sortKey) || !ORDERS.includes(order)) return fail("ARG");
  const selected = selectModules(
    engine.registry.list(),
    lang,
    minimum.value,
    maximum.value,
    sortKey,
    order === "desc",
    limit.value
  );
  const lines = [`RESULT count=${selected.ordered.length} shown=${selected.shown.length}`];
  for (const module of selected.shown) lines.push(formatRow(module));
  return { code: null, lines };
}

function resolveReport(engine, tokens) {
  if (tokens.length !== 0) return fail("ARG");
  return { code: null, lines: evaluateReport(engine.registry.list()) };
}

function route(engine, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length > 1) return { lines: ["ERR ARG"], stop: false };
    return { lines: [], stop: true };
  }
  let result;
  if (command === "REGISTER") result = resolveRegister(engine, tokens.slice(1));
  else if (command === "UPDATE") result = resolveUpdate(engine, tokens.slice(1));
  else if (command === "REMOVE") result = resolveRemove(engine, tokens.slice(1));
  else if (command === "ROLLBACK") result = resolveRollback(engine, tokens.slice(1));
  else if (command === "FILTER") result = resolveFilter(engine, tokens.slice(1));
  else if (command === "REPORT") result = resolveReport(engine, tokens.slice(1));
  else result = fail("COMMAND");
  const lines = result.code === null ? result.lines : [`ERR ${result.code}`];
  return { lines, stop: false };
}

function processStream(text) {
  const engine = createOperationEngine();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    if (line.trim().length === 0) continue;
    const result = route(engine, line);
    for (const output of result.lines) console.log(output);
    if (result.stop) break;
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  processStream(input);
}

main();
