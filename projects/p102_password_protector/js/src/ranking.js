"use strict";

const { parseIntToken } = require("./parser");

function rankKey(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  return a.id - b.id;
}

function rankedEntries(vault, limit) {
  const ordered = vault.allEntries().slice();
  ordered.sort(rankKey);
  return ordered.slice(0, limit);
}

function rankRow(position, entry) {
  return `RANKED ${position} ${entry.id} ${entry.service} ${entry.score}`;
}

function rankReport(vault, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const limit = parseIntToken(tokens[1], 1, 1000000);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const selected = rankedEntries(vault, limit);
  const lines = [`RANK ${selected.length}`];
  for (let i = 0; i < selected.length; i += 1) {
    lines.push(rankRow(i + 1, selected[i]));
  }
  return lines;
}

module.exports = { rankKey, rankedEntries, rankRow, rankReport };
