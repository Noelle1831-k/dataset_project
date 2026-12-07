// Predicate filtering and deterministic top-K leaderboards.
const { LexError, parseIntStrict } = require("./lexer");

class SearchError extends Error {
  constructor(code) {
    super(code);
    this.name = "SearchError";
    this.code = code;
  }
}

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function parseFilters(parts) {
  const criteria = { min: null, max: null, band: null };
  parts.forEach((part) => {
    const split = part.indexOf("=");
    if (split < 0) throw new SearchError("SYNTAX");
    const key = part.slice(0, split);
    const value = part.slice(split + 1);
    if (!(key in criteria) || criteria[key] !== null) throw new SearchError("ARG");
    if (key === "band") {
      criteria.band = value;
    } else {
      try { criteria[key] = parseIntStrict(value); }
      catch (error) { throw new SearchError("ARG"); }
    }
  });
  if (criteria.min !== null && criteria.max !== null && criteria.min > criteria.max) {
    throw new SearchError("ARG");
  }
  return criteria;
}

function filterCalculations(records, criteria) {
  const selected = records.filter((calc) => {
    if (criteria.min !== null && calc.value < criteria.min) return false;
    if (criteria.max !== null && calc.value > criteria.max) return false;
    if (criteria.band !== null && calc.band !== criteria.band) return false;
    return true;
  });
  selected.sort((left, right) => (left.value - right.value) ||
    compareIds(left.calcId, right.calcId));
  return selected;
}

function leaderboard(records, limit) {
  if (!Number.isInteger(limit) || limit <= 0) throw new SearchError("RANGE");
  const ranked = records.slice().sort((left, right) =>
    (right.value - left.value) || compareIds(left.calcId, right.calcId));
  return ranked.slice(0, limit);
}

function formatIds(records) {
  return records.length === 0 ? "-" : records.map((calc) => calc.calcId).join(",");
}

function formatRanked(records) {
  return records.length === 0 ? "-" :
    records.map((calc) => `${calc.calcId}:${calc.value}`).join(",");
}

module.exports = { SearchError, parseFilters, filterCalculations, leaderboard,
  formatIds, formatRanked };
