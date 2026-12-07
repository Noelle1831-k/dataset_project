"use strict";

const { parseFields, parseInteger, validKind, validText } = require("./lexer");

function parseFilter(tokens) {
  const decoded = parseFields(tokens, ["kind", "tag", "min", "max"]);
  if (!decoded.ok) return { ok: false, error: decoded.error };
  const fields = decoded.fields;
  const criteria = {};
  if (fields.kind !== undefined) {
    if (!validKind(fields.kind)) return { ok: false, error: "ERR ARG" };
    criteria.kind = fields.kind;
  }
  if (fields.tag !== undefined) {
    if (!validText(fields.tag)) return { ok: false, error: "ERR ARG" };
    criteria.tag = fields.tag;
  }
  for (const key of ["min", "max"]) {
    if (fields[key] === undefined) continue;
    const parsed = parseInteger(fields[key], 0, 1000);
    if (!parsed.ok) return { ok: false, error: parsed.error };
    criteria[key] = parsed.value;
  }
  if (criteria.min !== undefined && criteria.max !== undefined
      && criteria.min > criteria.max) {
    return { ok: false, error: "ERR RANGE" };
  }
  return { ok: true, criteria };
}

function matches(element, criteria) {
  if (criteria.kind !== undefined && element.kind !== criteria.kind) return false;
  if (criteria.tag !== undefined && element.tag !== criteria.tag) return false;
  if (criteria.min !== undefined && element.weight < criteria.min) return false;
  if (criteria.max !== undefined && element.weight > criteria.max) return false;
  return true;
}

function filterElements(elements, criteria) {
  return elements.filter((element) => matches(element, criteria))
    .sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
}

function leaderboard(elements, limit) {
  const ranked = elements.slice().sort((left, right) => {
    if (left.weight !== right.weight) return right.weight - left.weight;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
  if (limit <= 0) return [];
  return ranked.slice(0, limit);
}

module.exports = { parseFilter, matches, filterElements, leaderboard };
