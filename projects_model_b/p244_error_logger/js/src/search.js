"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const FILTER_KEYS = ["project", "module", "severity", "status"];
const BOARD_KEYS = FILTER_KEYS.concat(["k"]);

function parseFilters(args, allowEmpty = false) {
  lexer.requireKeys(args, FILTER_KEYS);
  const filters = {};
  if ("project" in args) filters.project = lexer.decodeName(args.project, 20);
  if ("module" in args) filters.module = lexer.decodeName(args.module, 20);
  if ("severity" in args) {
    const value = lexer.decodeName(args.severity);
    if (!domain.validSeverity(value)) throw new lexer.ParseError("ARG");
    filters.severity = value;
  }
  if ("status" in args) {
    const value = lexer.decodeName(args.status);
    if (!domain.validStatus(value)) throw new lexer.ParseError("ARG");
    filters.status = value;
  }
  if (Object.keys(filters).length === 0 && !allowEmpty) throw new lexer.ParseError("ARG");
  return filters;
}

function matches(record, filters) {
  if ("project" in filters && record.project !== filters.project) return false;
  if ("module" in filters && record.module !== filters.module) return false;
  if ("severity" in filters && record.severity !== filters.severity) return false;
  if ("status" in filters && record.status !== filters.status) return false;
  return true;
}

function rankComparator(tick) {
  return (left, right) => {
    const delta = domain.riskScore(right, tick) - domain.riskScore(left, tick);
    if (delta !== 0) return delta;
    const occurrenceDelta = right.occurrences - left.occurrences;
    if (occurrenceDelta !== 0) return occurrenceDelta;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  };
}

function filterRecords(registry, args) {
  const filters = parseFilters(args);
  const tick = registry.getTick();
  const chosen = registry.all().filter((record) => matches(record, filters));
  chosen.sort(rankComparator(tick));
  const lines = [`MATCH n=${chosen.length}`];
  for (const item of chosen) {
    lines.push(`ROW id=${item.id} project=${item.project} module=${item.module} severity=${item.severity} status=${item.status} occurrences=${item.occurrences} score=${domain.riskScore(item, tick)}`);
  }
  return lines;
}

function leaderboard(registry, args) {
  lexer.requireKeys(args, BOARD_KEYS, ["k"]);
  const topK = lexer.decodeInt(args.k, 1, 100);
  const filterArgs = {};
  for (const key of FILTER_KEYS) if (key in args) filterArgs[key] = args[key];
  const filters = parseFilters(filterArgs, true);
  const tick = registry.getTick();
  const chosen = registry.all().filter((record) => matches(record, filters));
  chosen.sort(rankComparator(tick));
  const lines = [`COUNT n=${chosen.length}`];
  chosen.slice(0, topK).forEach((item, index) => {
    lines.push(`RANK rank=${index + 1} id=${item.id} severity=${item.severity} score=${domain.riskScore(item, tick)}`);
  });
  return lines;
}

module.exports = { filterRecords, leaderboard, matches, parseFilters };
