"use strict";
const { MAX_VALUE, requireToken, renderRow } = require("./domain");
const { ProtocolError, parseInteger, parseOptions } = require("./lexer");
const { numericStats } = require("./metrics");

const SORT_FIELDS = new Set(["id", "value", "group", "tag"]);
const MAX_LIMIT = 300;

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function selectRecords(registry, group, tag, low, high) {
  return registry.ordered().filter((record) => {
    if (group !== undefined && record.group !== group) return false;
    if (tag !== undefined && record.tag !== tag) return false;
    return record.value >= low && record.value <= high;
  });
}

function sortRecords(records, field) {
  const copy = records.slice();
  if (field === "value") return copy.sort((a, b) => a.value - b.value || a.id - b.id);
  if (field === "group") return copy.sort((a, b) => compareText(a.group, b.group) || a.id - b.id);
  if (field === "tag") return copy.sort((a, b) => compareText(a.tag, b.tag) || a.id - b.id);
  return copy.sort((a, b) => a.id - b.id);
}

function filterSetup(args) {
  const options = parseOptions(args, ["group", "tag", "min", "max", "sort", "limit"]);
  const group = options.group === undefined ? undefined : requireToken(options.group, "BAD_GROUP");
  const tag = options.tag === undefined ? undefined : requireToken(options.tag, "BAD_TAG");
  const low = parseInteger(options.min || "0", 0, MAX_VALUE, "BAD_ARG");
  const high = parseInteger(options.max || String(MAX_VALUE), 0, MAX_VALUE, "BAD_ARG");
  if (low > high) throw new ProtocolError("BAD_ARG");
  const field = options.sort || "id";
  if (!SORT_FIELDS.has(field)) throw new ProtocolError("BAD_ARG");
  const limit = parseInteger(options.limit || String(MAX_LIMIT), 0, MAX_LIMIT, "BAD_ARG");
  return { group, tag, low, high, field, limit };
}

function filterLines(registry, args) {
  const setup = filterSetup(args);
  const matched = selectRecords(registry, setup.group, setup.tag, setup.low, setup.high);
  const rows = sortRecords(matched, setup.field).slice(0, setup.limit);
  return [`FILTER matched=${matched.length} shown=${rows.length}`]
    .concat(rows.map(renderRow), ["END"]);
}

function leaderboardLines(registry, args) {
  const options = parseOptions(args, ["k", "min_count"]);
  const k = parseInteger(options.k || "5", 1, 100, "BAD_ARG");
  const minimum = parseInteger(options.min_count || "1", 0, 100, "BAD_ARG");
  const groups = new Map();
  for (const record of registry.ordered()) {
    if (!groups.has(record.group)) groups.set(record.group, []);
    groups.get(record.group).push(record);
  }
  const ranked = [];
  for (const [name, records] of groups) {
    if (records.length >= minimum) {
      const stats = numericStats(records);
      ranked.push({ name, count: records.length, mean: stats.mean, median: stats.median });
    }
  }
  ranked.sort((a, b) => b.mean - a.mean || compareText(a.name, b.name));
  const shown = ranked.slice(0, k);
  const lines = [`LEADERBOARD groups=${shown.length}`];
  shown.forEach((item, index) => {
    lines.push(`RANK pos=${index + 1} group=${item.name} count=${item.count} mean=${item.mean} median=${item.median}`);
  });
  lines.push("END");
  return lines;
}

function createSearch(registry) {
  return {
    filterLines: (args) => filterLines(registry, args),
    leaderboardLines: (args) => leaderboardLines(registry, args),
  };
}

module.exports = { compareText, selectRecords, sortRecords, filterLines, leaderboardLines, createSearch };
