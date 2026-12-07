"use strict";

// QuickStudy command router and stdin -> stdout engine loop.

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

const ADD_KEYS = ["id", "title", "category", "pages", "rating", "minutes"];
const UPDATE_KEYS = ["id", "title", "category", "pages", "rating", "minutes"];
const FILTER_KEYS = ["category", "term", "min_rating", "max_rating",
  "min_minutes", "max_minutes"];
const NUMERIC_FIELDS = [
  ["pages", domain.PAGES_MIN, domain.PAGES_MAX],
  ["rating", domain.RATING_MIN, domain.RATING_MAX],
  ["minutes", domain.MINUTES_MIN, domain.MINUTES_MAX],
];

function errorLine(code) {
  return ["ERR " + domain.codeText(code)];
}

function optionalUint(pairs, key, low, high) {
  if (pairs[key] === undefined) {
    return { valid: true, value: null };
  }
  const value = lexer.parseUint(pairs[key]);
  if (value === null || value < low || value > high) {
    return { valid: false, value: null };
  }
  return { valid: true, value };
}

function handleAdd(engine, pairs) {
  if (lexer.unknownKeys(pairs, ADD_KEYS).length > 0) {
    return errorLine(domain.ERR_ARG);
  }
  for (const key of ADD_KEYS) {
    if (pairs[key] === undefined) {
      return errorLine(domain.ERR_ARG);
    }
  }
  if (!domain.validId(pairs.id)) {
    return errorLine(domain.ERR_ARG);
  }
  if (!domain.validWord(pairs.title, domain.TITLE_MAX, true)) {
    return errorLine(domain.ERR_ARG);
  }
  if (!domain.validWord(pairs.category, domain.CATEGORY_MAX, false)) {
    return errorLine(domain.ERR_ARG);
  }
  const pages = lexer.decodeUint(pairs, "pages", domain.PAGES_MIN, domain.PAGES_MAX);
  const rating = lexer.decodeUint(pairs, "rating", domain.RATING_MIN, domain.RATING_MAX);
  const minutes = lexer.decodeUint(pairs, "minutes", domain.MINUTES_MIN, domain.MINUTES_MAX);
  if (pages === null || rating === null || minutes === null) {
    return errorLine(domain.ERR_ARG);
  }
  const summary = domain.createSummary(pairs.id, pairs.title, pairs.category,
    pages, rating, minutes);
  const code = engine.applyAdd(summary);
  if (code !== domain.OK) {
    return errorLine(code);
  }
  return ["OK added id=" + pairs.id];
}

function handleUpdate(engine, pairs) {
  if (lexer.unknownKeys(pairs, UPDATE_KEYS).length > 0 || pairs.id === undefined) {
    return errorLine(domain.ERR_ARG);
  }
  if (!domain.validId(pairs.id)) {
    return errorLine(domain.ERR_ARG);
  }
  const updates = {};
  if (pairs.title !== undefined) {
    if (!domain.validWord(pairs.title, domain.TITLE_MAX, true)) {
      return errorLine(domain.ERR_ARG);
    }
    updates.title = pairs.title;
  }
  if (pairs.category !== undefined) {
    if (!domain.validWord(pairs.category, domain.CATEGORY_MAX, false)) {
      return errorLine(domain.ERR_ARG);
    }
    updates.category = pairs.category;
  }
  for (const [key, low, high] of NUMERIC_FIELDS) {
    if (pairs[key] !== undefined) {
      const value = lexer.decodeUint(pairs, key, low, high);
      if (value === null) {
        return errorLine(domain.ERR_ARG);
      }
      updates[key] = value;
    }
  }
  if (Object.keys(updates).length === 0) {
    return errorLine(domain.ERR_ARG);
  }
  const code = engine.applyUpdate(pairs.id, updates);
  if (code !== domain.OK) {
    return errorLine(code);
  }
  return ["OK updated id=" + pairs.id];
}

function handleRemove(engine, pairs) {
  if (lexer.unknownKeys(pairs, ["id"]).length > 0 || pairs.id === undefined) {
    return errorLine(domain.ERR_ARG);
  }
  if (!domain.validId(pairs.id)) {
    return errorLine(domain.ERR_ARG);
  }
  const code = engine.applyRemove(pairs.id);
  if (code !== domain.OK) {
    return errorLine(code);
  }
  return ["OK removed id=" + pairs.id];
}

function handleRollback(engine, pairs) {
  if (Object.keys(pairs).length > 0) {
    return errorLine(domain.ERR_ARG);
  }
  const result = engine.applyRollback();
  if (result.code !== domain.OK) {
    return errorLine(result.code);
  }
  return ["OK rollback id=" + result.sid + " op=" + result.op];
}

function handleFilter(engine, pairs) {
  if (lexer.unknownKeys(pairs, FILTER_KEYS).length > 0) {
    return errorLine(domain.ERR_ARG);
  }
  const criteria = {};
  if (pairs.category !== undefined) {
    if (!domain.validWord(pairs.category, domain.CATEGORY_MAX, false)) {
      return errorLine(domain.ERR_ARG);
    }
    criteria.category = pairs.category;
  }
  if (pairs.term !== undefined) {
    if (!domain.validWord(pairs.term, 24, false)) {
      return errorLine(domain.ERR_ARG);
    }
    criteria.term = pairs.term;
  }
  const spans = [["min_rating", domain.RATING_MIN, domain.RATING_MAX],
    ["max_rating", domain.RATING_MIN, domain.RATING_MAX],
    ["min_minutes", domain.MINUTES_MIN, domain.MINUTES_MAX],
    ["max_minutes", domain.MINUTES_MIN, domain.MINUTES_MAX]];
  for (const [key, low, high] of spans) {
    const decoded = optionalUint(pairs, key, low, high);
    if (!decoded.valid) {
      return errorLine(domain.ERR_ARG);
    }
    if (decoded.value !== null) {
      criteria[key] = decoded.value;
    }
  }
  if (criteria.min_rating !== undefined && criteria.max_rating !== undefined) {
    if (criteria.min_rating > criteria.max_rating) {
      return errorLine(domain.ERR_ARG);
    }
  }
  if (criteria.min_minutes !== undefined && criteria.max_minutes !== undefined) {
    if (criteria.min_minutes > criteria.max_minutes) {
      return errorLine(domain.ERR_ARG);
    }
  }
  const rows = search.filterRecords(engine.registry.records(), criteria);
  const lines = rows.map((record) => metrics.formatRow(record));
  lines.push("COUNT " + rows.length);
  return lines;
}

function handleLeaderboard(engine, pairs) {
  if (lexer.unknownKeys(pairs, ["k", "category"]).length > 0 || pairs.k === undefined) {
    return errorLine(domain.ERR_ARG);
  }
  const limit = lexer.decodeUint(pairs, "k", 1, 100);
  if (limit === null) {
    return errorLine(domain.ERR_ARG);
  }
  let records = engine.registry.records();
  if (pairs.category !== undefined) {
    if (!domain.validWord(pairs.category, domain.CATEGORY_MAX, false)) {
      return errorLine(domain.ERR_ARG);
    }
    records = search.filterRecords(records, { category: pairs.category });
  }
  const top = search.leaderboard(records, limit);
  const lines = [];
  let position = 0;
  for (const record of top) {
    position += 1;
    lines.push(metrics.formatRank(position, record));
  }
  lines.push("COUNT " + top.length);
  return lines;
}

function handleReport(engine, pairs) {
  if (lexer.unknownKeys(pairs, ["category"]).length > 0) {
    return errorLine(domain.ERR_ARG);
  }
  let records = engine.registry.records();
  if (pairs.category !== undefined) {
    if (!domain.validWord(pairs.category, domain.CATEGORY_MAX, false)) {
      return errorLine(domain.ERR_ARG);
    }
    records = search.filterRecords(records, { category: pairs.category });
  }
  return [metrics.formatReport(metrics.computeReport(records))];
}

function dispatch(engine, line) {
  const words = lexer.splitWords(line);
  if (words.length === 0) {
    return { lines: [], stop: false };
  }
  const command = words[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  const pairs = lexer.parsePairs(words.slice(1));
  if (pairs === null) {
    return { lines: errorLine(domain.ERR_SYNTAX), stop: false };
  }
  let lines;
  switch (command) {
    case "ADD":
      lines = handleAdd(engine, pairs);
      break;
    case "UPDATE":
      lines = handleUpdate(engine, pairs);
      break;
    case "REMOVE":
      lines = handleRemove(engine, pairs);
      break;
    case "ROLLBACK":
      lines = handleRollback(engine, pairs);
      break;
    case "FILTER":
      lines = handleFilter(engine, pairs);
      break;
    case "LEADERBOARD":
      lines = handleLeaderboard(engine, pairs);
      break;
    case "REPORT":
      lines = handleReport(engine, pairs);
      break;
    default:
      lines = errorLine(domain.ERR_CMD);
      break;
  }
  return { lines, stop: false };
}

function run() {
  const engine = ops.createOperationEngine(registry.createRegistry(),
    journal.createJournal());
  let input = "";
  try {
    input = fs.readFileSync(0, "utf8");
  } catch (err) {
    input = "";
  }
  const rows = input.split("\n");
  for (const raw of rows) {
    const outcome = dispatch(engine, raw);
    for (const line of outcome.lines) {
      console.log(line);
    }
    if (outcome.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { run, dispatch };
