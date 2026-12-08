"use strict";
const ARCHETYPES = ["RUSH", "CONTROL", "ECON", "HYBRID"];
const ACTIONS = ["CLAIM", "BUILD", "STRIKE", "ADAPT"];
const FILTER_KEYS = ["archetype", "min_score", "sort", "limit"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseIntStrict(token, low, high) {
  if (!/^\d+$/.test(token)) throw new LexError("TYPE");
  const value = parseInt(token, 10);
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

function parseIdent(token) {
  if (!token || token.length > 16 || !/^[A-Za-z0-9][A-Za-z0-9_-]*$/.test(token)) {
    throw new LexError("ID");
  }
  return token;
}

function parseArchetype(token) {
  if (!ARCHETYPES.includes(token)) throw new LexError("ARG");
  return token;
}

function parseAction(token) {
  if (!ACTIONS.includes(token)) throw new LexError("ARG");
  return token;
}

function parseFilterArgs(tokens) {
  const spec = { archetype: null, min_score: 0, sort: "score", limit: 5 };
  const seen = new Set();
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[1] === "" || !FILTER_KEYS.includes(parts[0])) {
      throw new LexError("SYNTAX");
    }
    const key = parts[0];
    if (seen.has(key)) throw new LexError("SYNTAX");
    seen.add(key);
    if (key === "archetype") spec.archetype = parseArchetype(parts[1]);
    else if (key === "min_score") spec.min_score = parseIntStrict(parts[1], 0, 100000);
    else if (key === "limit") spec.limit = parseIntStrict(parts[1], 1, 50);
    else if (parts[1] === "score" || parts[1] === "id") spec.sort = parts[1];
    else throw new LexError("ARG");
  }
  return spec;
}

module.exports = { ARCHETYPES, ACTIONS, LexError, tokenize, parseIntStrict,
  parseIdent, parseArchetype, parseAction, parseFilterArgs };
