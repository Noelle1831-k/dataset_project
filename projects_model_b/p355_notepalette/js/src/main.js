"use strict";

const fs = require("fs");
const { CATEGORIES } = require("./domain");
const { checkKeys, parseUint, parseWord, tokenize } = require("./lexer");
const { createJournal } = require("./journal");
const { paletteStats, renderDetail, renderFilter, renderRank } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterPalettes, rankPalettes, sortColors } = require("./search");

const registry = createRegistry();
const journal = createJournal();
const engine = createOperationEngine(registry, journal);

function handleReport(opts) {
  try {
    const mode = opts.mode;
    if (mode === "detail") {
      checkKeys(opts, ["mode", "id"]);
      const palette = registry.get(parseWord(opts.id, 12));
      if (palette === undefined) return ["ERR NOT_FOUND"];
      return renderDetail(palette, paletteStats(palette), sortColors(palette.colors));
    }
    if (mode === "filter") {
      checkKeys(opts, ["mode"], ["category", "sort", "limit"]);
      const category = opts.category === undefined ? "all" : opts.category;
      if (category !== "all" && !CATEGORIES.includes(category)) return ["ERR BAD_ARG"];
      const sortKey = opts.sort === undefined ? "name" : opts.sort;
      if (!["name", "count", "balance", "contrast"].includes(sortKey)) return ["ERR BAD_ARG"];
      const limit = parseUint(opts.limit === undefined ? "5" : opts.limit, 1, 20);
      const result = filterPalettes(registry, category, sortKey, limit);
      return renderFilter(category, sortKey, result.matched, result.rows);
    }
    if (mode === "rank") {
      checkKeys(opts, ["mode"], ["metric", "limit"]);
      const metric = opts.metric === undefined ? "count" : opts.metric;
      if (!["count", "contrast", "balance"].includes(metric)) return ["ERR BAD_ARG"];
      const limit = parseUint(opts.limit === undefined ? "5" : opts.limit, 1, 20);
      const result = rankPalettes(registry, metric, limit);
      return renderRank(metric, result.total, result.rows);
    }
    return ["ERR BAD_ARG"];
  } catch (error) {
    return ["ERR BAD_ARG"];
  }
}

function dispatch(verb, opts) {
  const routes = {
    CREATE: engine.create,
    ADD: engine.add,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    REORDER: engine.reorder,
    ROLLBACK: engine.rollback,
  };
  if (verb === "REPORT") return handleReport(opts);
  if (!Object.prototype.hasOwnProperty.call(routes, verb)) return ["ERR UNKNOWN_CMD"];
  const result = routes[verb](opts);
  return [result.ok ? result.line : "ERR " + result.code];
}

function run() {
  const source = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of source.split(/\r?\n/)) {
    const line = raw.trim();
    if (!line || line.startsWith("#")) continue;
    let parsed;
    try {
      parsed = tokenize(line);
    } catch (error) {
      output.push("ERR SYNTAX");
      continue;
    }
    if (parsed === null) continue;
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") break;
    for (const text of dispatch(parsed.verb, parsed.opts)) output.push(text);
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

run();
module.exports = { handleReport, dispatch, run };
