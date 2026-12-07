// Predicate filtering, deterministic sorting, and bounded result scans.
const { CliError, decodeInt, decodeWord, requireFields } = require("./lexer");
const { KINDS, STYLES, areaOf } = require("./domain");
const { compareId } = require("./registry");
const FILTER_FIELDS = ["kind", "style", "layer", "minx", "maxx", "sort", "order", "limit"];
const SORT_KEYS = ["id", "x", "y", "area", "layer"];

function optionalInt(text, low, high) {
  return text === undefined ? null : decodeInt(text, low, high);
}

function choice(text, allowed) {
  if (text === undefined) return null;
  const word = decodeWord(text);
  if (!allowed.includes(word)) throw new CliError("ARG");
  return word;
}

function compareEntries(left, right, key, order) {
  if (key === "id") {
    const base = compareId(left.id, right.id);
    return order === "desc" ? -base : base;
  }
  const leftValue = { x: left.x, y: left.y, area: areaOf(left), layer: left.layer }[key];
  const rightValue = { x: right.x, y: right.y, area: areaOf(right), layer: right.layer }[key];
  const difference = leftValue - rightValue;
  if (difference !== 0) return order === "desc" ? -difference : difference;
  return compareId(left.id, right.id);
}

function query(registry, fields) {
  requireFields(fields, FILTER_FIELDS, []);
  const kind = choice(fields.kind, KINDS);
  const style = choice(fields.style, STYLES);
  const layer = optionalInt(fields.layer, 0, 99);
  const minx = optionalInt(fields.minx, 0, 10000);
  const maxx = optionalInt(fields.maxx, 0, 10000);
  if (minx !== null && maxx !== null && minx > maxx) throw new CliError("ARG");
  const sortKey = choice(fields.sort, SORT_KEYS) || "id";
  const order = choice(fields.order, ["asc", "desc"]) || "asc";
  const limit = optionalInt(fields.limit, 0, 1000);
  const matches = [];
  for (const entry of registry.all()) {
    if (kind !== null && entry.kind !== kind) continue;
    if (style !== null && entry.style !== style) continue;
    if (layer !== null && entry.layer !== layer) continue;
    if (minx !== null && entry.x < minx) continue;
    if (maxx !== null && entry.x > maxx) continue;
    matches.push(entry);
  }
  matches.sort((a, b) => compareEntries(a, b, sortKey, order));
  return limit === null ? matches : matches.slice(0, limit);
}

module.exports = { query, compareEntries };
