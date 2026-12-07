"use strict";

const fs = require("fs");
const {
  MAX_LIMIT, MAX_MINUTES, MAX_PERIOD, MAX_ROLLBACK, SORT_FIELDS,
} = require("./domain");
const { createJournal } = require("./journal");
const {
  decodeCategory, decodeIdent, decodeInt, parseOptions, requireArity, tokenize,
} = require("./lexer");
const {
  computeReport, renderBoard, renderQuery, renderReport,
} = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { queryRows, topCategories } = require("./search");

function handleQuery(tokens, registry) {
  const allowed = {
    category: true, min: true, max: true, sort: true, order: true, limit: true,
  };
  const options = parseOptions(tokens.slice(1), allowed);
  let category;
  if (Object.prototype.hasOwnProperty.call(options, "category")) {
    category = decodeCategory(options.category);
  }
  const low = decodeInt(options.min || "0", 0, MAX_PERIOD);
  const high = decodeInt(options.max || String(MAX_PERIOD), 0, MAX_PERIOD);
  if (low > high) {
    return ["ERR RANGE"];
  }
  const field = options.sort || "id";
  if (!SORT_FIELDS.includes(field)) {
    return ["ERR ARG"];
  }
  const order = options.order || "asc";
  if (order !== "asc" && order !== "desc") {
    return ["ERR ARG"];
  }
  const limit = decodeInt(options.limit || String(MAX_LIMIT), 0, MAX_LIMIT);
  const result = queryRows(registry.entries(), category, low, high, field, order, limit);
  return renderQuery(result.matched, result.rows);
}

function handleReport(tokens, registry) {
  if (tokens.length > 2) {
    return ["ERR SYNTAX"];
  }
  let category;
  if (tokens.length === 2) {
    const options = parseOptions(tokens.slice(1), { category: true });
    category = decodeCategory(options.category);
  }
  let entries = registry.entries();
  if (category !== undefined) {
    entries = entries.filter((activity) => activity.category === category);
  }
  return [renderReport(computeReport(entries))];
}

function route(tokens, engine, registry) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) {
      return { lines: ["ERR SYNTAX"], stop: false };
    }
    return { lines: [], stop: true };
  }
  try {
    if (command === "ADD") {
      requireArity(tokens, 4);
      const ident = decodeIdent(tokens[1]);
      const category = decodeCategory(tokens[2]);
      const minutes = decodeInt(tokens[3], 1, MAX_MINUTES);
      return { lines: engine.add(ident, category, minutes), stop: false };
    }
    if (command === "UPDATE") {
      requireArity(tokens, 3);
      const ident = decodeIdent(tokens[1]);
      const minutes = decodeInt(tokens[2], 1, MAX_MINUTES);
      return { lines: engine.update(ident, minutes), stop: false };
    }
    if (command === "REMOVE") {
      requireArity(tokens, 2);
      return { lines: engine.remove(decodeIdent(tokens[1])), stop: false };
    }
    if (command === "QUERY") {
      return { lines: handleQuery(tokens, registry), stop: false };
    }
    if (command === "REPORT") {
      return { lines: handleReport(tokens, registry), stop: false };
    }
    if (command === "LEADERBOARD") {
      requireArity(tokens, 2);
      const limit = decodeInt(tokens[1], 1, MAX_ROLLBACK);
      const result = topCategories(registry.entries(), limit);
      return { lines: renderBoard(result.groups, result.selected), stop: false };
    }
    if (command === "ROLLBACK") {
      requireArity(tokens, 2);
      const steps = decodeInt(tokens[1], 0, MAX_ROLLBACK);
      return { lines: engine.rollback(steps), stop: false };
    }
    return { lines: ["ERR UNKNOWN"], stop: false };
  } catch (error) {
    return { lines: [error.code || "ERR ARG"], stop: false };
  }
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const text = fs.readFileSync(0, "utf8");
  const inputLines = text.split(/\r?\n/);
  const output = [];
  for (const raw of inputLines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = route(tokens, engine, registry);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { route, run };
