// Predicate filtering, stable ordering, and deterministic top-K ranking.
const { KINDS, STATUSES, DomainError, canonical } = require("./domain");
const { decodeInt } = require("./lexer");
const { formatAsset, formatRank } = require("./metrics");

const FILTER_KEYS = ["kind", "status", "min_score", "max_score", "sort", "order"];
const LEADER_KEYS = ["n", "kind", "status"];

function prepare(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new DomainError("BAD_ARG");
  }
  const result = {};
  if (fields.kind !== undefined) result.kind = canonical(fields.kind.toUpperCase(), KINDS);
  if (fields.status !== undefined) result.status = canonical(fields.status.toUpperCase(), STATUSES);
  return result;
}

function selectAssets(assets, kind, status, low, high) {
  return assets.filter((asset) => {
    if (kind !== undefined && asset.kind !== kind) return false;
    if (status !== undefined && asset.status !== status) return false;
    return asset.score >= low && asset.score <= high;
  });
}

function filtered(registry, fields) {
  const pred = prepare(fields, FILTER_KEYS);
  const low = fields.min_score === undefined ? 0 : decodeInt(fields.min_score);
  const high = fields.max_score === undefined ? 1000 : decodeInt(fields.max_score);
  if (low === null || high === null || low < 0 || high > 1000 || low > high) {
    throw new DomainError("BAD_ARG");
  }
  const sortKey = (fields.sort || "id").toLowerCase();
  const order = (fields.order || "asc").toLowerCase();
  if (!["id", "score", "complexity"].includes(sortKey) || !["asc", "desc"].includes(order)) {
    throw new DomainError("BAD_ARG");
  }
  const chosen = selectAssets(registry.allAssets(), pred.kind, pred.status, low, high);
  chosen.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  if (sortKey !== "id") {
    chosen.sort((left, right) => {
      const delta = left[sortKey] - right[sortKey];
      return order === "desc" ? -delta : delta;
    });
  }
  return [`FILTER count=${chosen.length}`, ...chosen.map(formatAsset)];
}

function leaderboard(registry, fields) {
  const pred = prepare(fields, LEADER_KEYS);
  const n = fields.n === undefined ? 3 : decodeInt(fields.n);
  if (n === null || n < 1 || n > 20) throw new DomainError("BAD_ARG");
  const chosen = selectAssets(registry.allAssets(), pred.kind, pred.status, 0, 1000);
  chosen.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  chosen.sort((left, right) => right.complexity - left.complexity);
  chosen.sort((left, right) => right.score - left.score);
  const top = chosen.slice(0, n);
  const lines = [`LEADERBOARD count=${top.length}`];
  top.forEach((asset, index) => lines.push(formatRank(index + 1, asset)));
  return lines;
}

module.exports = { filtered, leaderboard };
