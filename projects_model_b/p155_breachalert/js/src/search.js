"use strict";
// Filter predicates, stable sorting, and ranked leaderboards.

const lexer = require("./lexer");

const STRING_FIELDS = ["id", "asset", "category", "status"];
const NUMERIC_FIELDS = ["severity", "confidence", "score", "alert"];
const ALL_FIELDS = STRING_FIELDS.concat(NUMERIC_FIELDS);

function parseFilters(tokens) {
  if (tokens.length > 4) return { error: "ARG" };
  const predicates = [];
  for (let i = 0; i < tokens.length; i += 1) {
    const parsed = lexer.parseFilter(tokens[i]);
    if (parsed === undefined) return { error: "ARG" };
    if (!ALL_FIELDS.includes(parsed.key)) return { error: "FIELD" };
    if (STRING_FIELDS.includes(parsed.key)) {
      if (parsed.operator !== "=") return { error: "ARG" };
      predicates.push(parsed);
    } else {
      const value = lexer.parseIntStrict(parsed.value);
      if (value === undefined) return { error: "ARG" };
      predicates.push({ key: parsed.key, operator: parsed.operator, value });
    }
  }
  return { predicates };
}

function valueOf(finding, key) {
  if (key === "id") return finding.ident;
  if (key === "alert") return finding.alert;
  return finding[key];
}

function matches(finding, predicates) {
  for (let i = 0; i < predicates.length; i += 1) {
    const predicate = predicates[i];
    const actual = valueOf(finding, predicate.key);
    if (predicate.operator === "=" && actual !== predicate.value) return false;
    if (predicate.operator === ">=" && actual < predicate.value) return false;
    if (predicate.operator === "<=" && actual > predicate.value) return false;
    if (predicate.operator === ">" && actual <= predicate.value) return false;
    if (predicate.operator === "<" && actual >= predicate.value) return false;
  }
  return true;
}

function filterFindings(registry, predicates) {
  return registry.sortedItems().filter(function retain(finding) {
    return matches(finding, predicates);
  });
}

function compareFindings(left, right) {
  if (left.score !== right.score) return right.score - left.score;
  if (left.severity !== right.severity) return right.severity - left.severity;
  if (left.ident < right.ident) return -1;
  if (left.ident > right.ident) return 1;
  return 0;
}

function leaderboard(registry, top) {
  return registry.sortedItems().sort(compareFindings).slice(0, top);
}

module.exports = { parseFilters, matches, filterFindings, leaderboard };
