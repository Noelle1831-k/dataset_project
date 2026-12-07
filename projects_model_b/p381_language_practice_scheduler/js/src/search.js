"use strict";

const domain = require("./domain");
const lex = require("./lexer");

function compareRank(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  return left.sid - right.sid;
}

function decodeFilter(tokens) {
  lex.requireArity(tokens, 4);
  const skill = tokens[1] === "any" ? "any" : lex.decodeSkill(tokens[1], domain.SKILLS);
  const minMinutes = lex.decodeInt(tokens[2], 0, 100000);
  const minScore = lex.decodeInt(tokens[3], 0, 10000);
  return { skill, minMinutes, minScore };
}

function applyFilter(registry, skill, minMinutes, minScore) {
  const rows = [];
  for (const session of registry.all()) {
    if (skill !== "any" && session.skill !== skill) {
      continue;
    }
    if (session.minutes < minMinutes) {
      continue;
    }
    if (session.score < minScore) {
      continue;
    }
    rows.push(session);
  }
  rows.sort(compareRank);
  const lines = ["COUNT " + rows.length];
  for (const session of rows) {
    lines.push(domain.sessionRow(session));
  }
  return lines;
}

function buildLeaderboard(registry, k) {
  const items = registry.all();
  if (items.length === 0) {
    throw new domain.DomainError("EMPTY");
  }
  items.sort(compareRank);
  const lines = [];
  const limit = Math.min(k, items.length);
  for (let index = 0; index < limit; index += 1) {
    const session = items[index];
    lines.push("RANK " + (index + 1) + " id=" + session.sid
      + " score=" + session.score + " lang=" + session.lang);
  }
  return lines;
}

module.exports = { compareRank, decodeFilter, applyFilter, buildLeaderboard };
