"use strict";

const { LexError, requireKeys, optionalInt } = require("./lexer");
const { KINDS, VERDICTS, normalizeEnum, riskBand, isAlert } = require("./domain");

function compareRecords(left, right, sortKey, descending) {
  let first;
  let second;
  if (sortKey === "score") {
    first = left.score;
    second = right.score;
  } else if (sortKey === "name") {
    first = left.name;
    second = right.name;
  } else {
    first = left.id;
    second = right.id;
  }
  if (first < second) return descending ? 1 : -1;
  if (first > second) return descending ? -1 : 1;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterRecords(registry, args) {
  requireKeys(args, ["kind", "verdict", "min", "max", "sort", "order", "limit"], []);
  const kind = Object.hasOwn(args, "kind")
    ? normalizeEnum(args.kind, KINDS, "KIND") : undefined;
  const verdict = Object.hasOwn(args, "verdict")
    ? normalizeEnum(args.verdict, VERDICTS, "VERDICT") : undefined;
  const minimum = optionalInt(args, "min", 0);
  const maximum = optionalInt(args, "max", 10000);
  if (minimum < 0 || maximum > 10000 || minimum > maximum) {
    throw new LexError("RANGE");
  }
  const sortKey = (args.sort || "id").toLowerCase();
  if (!["score", "id", "name"].includes(sortKey)) throw new LexError("SYNTAX");
  const order = (args.order || "asc").toLowerCase();
  if (!["asc", "desc"].includes(order)) throw new LexError("SYNTAX");
  const limit = optionalInt(args, "limit", 50);
  if (limit < 1 || limit > 100) throw new LexError("RANGE");

  const rows = registry.ordered().filter((record) =>
    (kind === undefined || record.kind === kind)
    && (verdict === undefined || record.verdict === verdict)
    && record.score >= minimum && record.score <= maximum);
  rows.sort((a, b) => compareRecords(a, b, sortKey, order === "desc"));
  const emitted = rows.slice(0, limit);
  const lines = [`ROWS ${emitted.length}`];
  for (const record of emitted) {
    lines.push(`ROW id=${record.id} name=${record.name} kind=${record.kind} `
      + `score=${record.score} verdict=${record.verdict} band=${riskBand(record.score)} `
      + `alert=${isAlert(record) ? 1 : 0}`);
  }
  return lines;
}

function leaderboard(registry, args) {
  requireKeys(args, ["k", "kind"], []);
  const top = optionalInt(args, "k", 5);
  if (top < 1 || top > 20) throw new LexError("RANGE");
  const kind = Object.hasOwn(args, "kind")
    ? normalizeEnum(args.kind, KINDS, "KIND") : undefined;
  const rows = registry.ordered().filter((record) =>
    kind === undefined || record.kind === kind);
  rows.sort((a, b) => compareRecords(a, b, "score", true));
  const selected = rows.slice(0, top);
  const lines = [`RANK ${selected.length}`];
  selected.forEach((record, index) => {
    lines.push(`RANK ${index + 1} id=${record.id} name=${record.name} `
      + `score=${record.score} verdict=${record.verdict} band=${riskBand(record.score)}`);
  });
  return lines;
}

module.exports = { filterRecords, leaderboard };
