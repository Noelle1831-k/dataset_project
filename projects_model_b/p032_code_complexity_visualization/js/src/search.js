// Predicate filtering, stable multi-key ordering and Top-K ranking.
const { GRADE_RANK } = require("./domain");
const { ParseError, parseUnsigned, parseChoice, ensureKeys } = require("./lexer");

const FILTER_KEYS = ["lang", "grade", "risk_min", "risk_max", "cyclo_min",
  "cyclo_max", "depth_min", "depth_max", "dup_min", "dup_max",
  "sort", "order", "limit"];
const SORT_KEYS = ["id", "risk", "grade", "loc", "cyclo", "depth", "dup"];
const LEADER_METRICS = ["risk", "loc", "cyclo", "depth", "dup"];

function bound(pairs, key, high) {
  return key in pairs ? parseUnsigned(pairs[key], 0, high) : null;
}

function buildFilter(pairs) {
  ensureKeys(pairs, FILTER_KEYS);
  const criteria = { lang: null, grade: null, sort: "id", order: "asc", limit: 0 };
  if ("lang" in pairs) criteria.lang = parseChoice(pairs.lang, ["c", "cpp", "js", "py"]);
  if ("grade" in pairs) {
    const grade = pairs.grade.toUpperCase();
    if (!(grade in GRADE_RANK)) throw new ParseError("ARG");
    criteria.grade = grade;
  }
  for (const field of ["risk", "cyclo", "depth", "dup"]) {
    const top = field === "risk" || field === "cyclo" ? 10000 : 1000;
    criteria[`${field}_min`] = bound(pairs, `${field}_min`, top);
    criteria[`${field}_max`] = bound(pairs, `${field}_max`, top);
    const low = criteria[`${field}_min`];
    const high = criteria[`${field}_max`];
    if (low !== null && high !== null && low > high) throw new ParseError("ARG");
  }
  criteria.sort = parseChoice(pairs.sort || "id", SORT_KEYS);
  criteria.order = parseChoice(pairs.order || "asc", ["asc", "desc"]);
  criteria.limit = parseUnsigned(pairs.limit || "0", 0, 1000);
  return criteria;
}

function buildLeaderboard(pairs) {
  ensureKeys(pairs, ["metric", "top", "order"]);
  return [parseChoice(pairs.metric || "risk", LEADER_METRICS),
    parseUnsigned(pairs.top || "3", 1, 100),
    parseChoice(pairs.order || "desc", ["asc", "desc"])];
}

function compareText(left, right) {
  if (left < right) return -1;
  return left > right ? 1 : 0;
}

function sortValue(snippet, key) {
  if (key === "id") return snippet.ident;
  if (key === "lang") return snippet.lang;
  if (key === "grade") return GRADE_RANK[snippet.grade];
  return snippet[key];
}

function compareItems(left, right, key, direction) {
  if (key === "id") {
    const order = compareText(left.ident, right.ident);
    return direction === "desc" ? -order : order;
  }
  const a = sortValue(left, key);
  const b = sortValue(right, key);
  let primary = 0;
  if (typeof a === "number") primary = a < b ? -1 : a > b ? 1 : 0;
  else primary = compareText(a, b);
  if (primary !== 0) return direction === "desc" ? -primary : primary;
  return compareText(left.ident, right.ident);
}

function orderItems(items, key, direction) {
  return items.slice().sort((left, right) => compareItems(left, right, key, direction));
}

function matches(snippet, criteria) {
  if (criteria.lang !== null && snippet.lang !== criteria.lang) return false;
  if (criteria.grade !== null && snippet.grade !== criteria.grade) return false;
  for (const field of ["risk", "cyclo", "depth", "dup"]) {
    const low = criteria[`${field}_min`];
    const high = criteria[`${field}_max`];
    const value = snippet[field];
    if (low !== null && value < low) return false;
    if (high !== null && value > high) return false;
  }
  return true;
}

function filterItems(items, criteria) {
  let chosen = items.filter((item) => matches(item, criteria));
  chosen = orderItems(chosen, criteria.sort, criteria.order);
  return criteria.limit > 0 ? chosen.slice(0, criteria.limit) : chosen;
}

function rankedItems(items, metric, direction, top) {
  return orderItems(items, metric, direction).slice(0, top);
}

module.exports = { buildFilter, buildLeaderboard, filterItems, rankedItems };
