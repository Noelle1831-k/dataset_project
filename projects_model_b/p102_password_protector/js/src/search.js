"use strict";

const { STATUSES, validLabel } = require("./domain");
const { intField, makeError, requireKeys } = require("./lexer");
const { formatRank, formatRecord } = require("./metrics");

function readStatus(tokens) {
  if (!Object.prototype.hasOwnProperty.call(tokens, "status")) return null;
  const status = tokens.status.toUpperCase();
  if (!STATUSES.includes(status)) throw makeError("ARG");
  return status;
}

function filterArgs(tokens) {
  requireKeys(tokens, [], ["id", "service", "status", "min", "max"]);
  const ident = Object.prototype.hasOwnProperty.call(tokens, "id") ? tokens.id : null;
  const service = Object.prototype.hasOwnProperty.call(tokens, "service") ? tokens.service : null;
  if (ident !== null && !validLabel(ident, 32)) throw makeError("ARG");
  if (service !== null && !validLabel(service, 24)) throw makeError("ARG");
  const low = Object.prototype.hasOwnProperty.call(tokens, "min")
    ? intField(tokens, "min", 0, 10000) : 0;
  const high = Object.prototype.hasOwnProperty.call(tokens, "max")
    ? intField(tokens, "max", 0, 10000) : 10000;
  if (low > high) throw makeError("RANGE");
  return { ident, service, status: readStatus(tokens), low, high };
}

function createSearch(registry) {
  function filter(tokens) {
    const args = filterArgs(tokens);
    const matches = [];
    for (const row of registry.activeRows()) {
      if (args.ident !== null && row.ident !== args.ident) continue;
      if (args.service !== null && row.service !== args.service) continue;
      if (args.status !== null && row.status !== args.status) continue;
      if (row.score < args.low || row.score > args.high) continue;
      matches.push(row);
    }
    const lines = [`COUNT ${matches.length}`];
    for (const row of matches) lines.push(formatRecord(row));
    return lines;
  }

  function leaderboard(tokens) {
    requireKeys(tokens, [], ["k", "min", "status"]);
    const k = Object.prototype.hasOwnProperty.call(tokens, "k")
      ? intField(tokens, "k", 1, 100) : 5;
    const low = Object.prototype.hasOwnProperty.call(tokens, "min")
      ? intField(tokens, "min", 0, 10000) : 0;
    const status = readStatus(tokens);
    const rows = [];
    for (const row of registry.activeRows()) {
      if (row.score < low) continue;
      if (status !== null && row.status !== status) continue;
      rows.push(row);
    }
    rows.sort((left, right) => {
      if (left.score !== right.score) return right.score - left.score;
      if (left.age !== right.age) return left.age - right.age;
      if (left.ident < right.ident) return -1;
      if (left.ident > right.ident) return 1;
      return 0;
    });
    const selected = rows.slice(0, k);
    const lines = [`TOP ${selected.length}`];
    selected.forEach((row, index) => lines.push(formatRank(index + 1, row)));
    return lines;
  }

  return { filter, leaderboard };
}

module.exports = { createSearch, filterArgs, readStatus };
