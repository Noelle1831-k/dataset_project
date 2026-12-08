"use strict";

const { CliError, decodeChoice, decodeInt, rejectUnknown } = require("./lexer");
const { MOTIFS, BLENDS } = require("./domain");

const FILTER_KEYS = ["motif", "blend", "min_scale", "max_scale", "min_opacity",
  "max_opacity", "min_score", "max_score", "sort", "order", "limit"];
const SORT_KEYS = ["id", "score", "scale", "rotation", "opacity"];
const ORDERS = ["asc", "desc"];

function orderPids(left, right) {
  if (left.pid < right.pid) return -1;
  if (left.pid > right.pid) return 1;
  return 0;
}

function sortValue(pattern, key) {
  return key === "id" ? pattern.pid : pattern[key];
}

function selectPatterns(registry, fields) {
  rejectUnknown(fields, FILTER_KEYS);
  const lowScale = decodeInt(fields.min_scale || "0", 0, 1000);
  const highScale = decodeInt(fields.max_scale || "1000", 0, 1000);
  const lowOpacity = decodeInt(fields.min_opacity || "0", 0, 10000);
  const highOpacity = decodeInt(fields.max_opacity || "10000", 0, 10000);
  const lowScore = decodeInt(fields.min_score || "0", 0, 100000);
  const highScore = decodeInt(fields.max_score || "100000", 0, 100000);
  if (lowScale > highScale || lowOpacity > highOpacity || lowScore > highScore) {
    throw new CliError("ERR_RANGE");
  }
  const motif = "motif" in fields ? decodeChoice(fields.motif, MOTIFS) : null;
  const blend = "blend" in fields ? decodeChoice(fields.blend, BLENDS) : null;
  const sortKey = decodeChoice(fields.sort || "id", SORT_KEYS);
  const order = decodeChoice(fields.order || "asc", ORDERS);
  const limit = decodeInt(fields.limit || "1000", 1, 1000);
  const matches = registry.all().filter((pattern) =>
    (motif === null || pattern.motif === motif) &&
    (blend === null || pattern.blend === blend) &&
    lowScale <= pattern.scale && pattern.scale <= highScale &&
    lowOpacity <= pattern.opacity && pattern.opacity <= highOpacity &&
    lowScore <= pattern.score && pattern.score <= highScore);
  matches.sort((left, right) => {
    const a = sortValue(left, sortKey);
    const b = sortValue(right, sortKey);
    let result = 0;
    if (a < b) result = -1;
    else if (a > b) result = 1;
    if (order === "desc") result = -result;
    return result === 0 ? orderPids(left, right) : result;
  });
  return { matches, limit };
}

function leaderboard(registry, fields) {
  rejectUnknown(fields, ["k"]);
  if (!("k" in fields)) throw new CliError("ERR_ARG");
  const k = decodeInt(fields.k, 1, 100);
  const ranked = registry.all().sort((left, right) => {
    if (right.score !== left.score) return right.score - left.score;
    if (right.opacity !== left.opacity) return right.opacity - left.opacity;
    return orderPids(left, right);
  });
  return ranked.slice(0, k);
}

module.exports = { selectPatterns, leaderboard, orderPids };
