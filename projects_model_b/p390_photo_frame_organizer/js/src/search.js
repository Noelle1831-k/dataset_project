// Predicate evaluation, stable multi-key sorting, and leaderboard ranking.

const { STATUSES, frameArea } = require("./domain");
const { ParseError, decodeInt, decodeToken } = require("./lexer");

const FILTER_KEYS = ["theme", "status", "tag", "min_width", "max_width",
  "min_height", "max_height", "min_rating", "max_rating", "min_area",
  "max_area", "sort", "order", "limit"];
const SORT_KEYS = ["id", "rating", "width", "height", "area"];
const BOARD_KEYS = ["metric", "top"];

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function decodeVersion(value) {
  return decodeInt(value, 0, 100000);
}

function parseFilter(pairs) {
  for (const key of Object.keys(pairs)) {
    if (!FILTER_KEYS.includes(key)) throw new ParseError("ARG");
  }
  const criteria = Object.create(null);
  if (pairs.theme !== undefined) criteria.theme = decodeToken(pairs.theme, 16);
  if (pairs.status !== undefined) {
    if (!STATUSES.includes(pairs.status)) throw new ParseError("ARG");
    criteria.status = pairs.status;
  }
  if (pairs.tag !== undefined) criteria.tag = decodeToken(pairs.tag, 12);
  const bounds = {
    min_width: [1, 2000], max_width: [1, 2000],
    min_height: [1, 2000], max_height: [1, 2000],
    min_rating: [0, 100], max_rating: [0, 100],
    min_area: [1, 4000000], max_area: [1, 4000000],
    limit: [0, 100],
  };
  for (const key of Object.keys(bounds)) {
    if (pairs[key] !== undefined) {
      criteria[key] = decodeInt(pairs[key], bounds[key][0], bounds[key][1]);
    }
  }
  criteria.sort = pairs.sort === undefined ? "id" : pairs.sort;
  if (!SORT_KEYS.includes(criteria.sort)) throw new ParseError("ARG");
  criteria.order = pairs.order === undefined ? "asc" : pairs.order;
  if (!["asc", "desc"].includes(criteria.order)) throw new ParseError("ARG");
  criteria.limit = criteria.limit === undefined ? 50 : criteria.limit;
  return criteria;
}

function matches(frame, criteria) {
  if (criteria.theme !== undefined && frame.theme !== criteria.theme) return false;
  if (criteria.status !== undefined && frame.status !== criteria.status) return false;
  if (criteria.tag !== undefined && !frame.tags.includes(criteria.tag)) return false;
  if (criteria.min_width !== undefined && frame.width < criteria.min_width) return false;
  if (criteria.max_width !== undefined && frame.width > criteria.max_width) return false;
  if (criteria.min_height !== undefined && frame.height < criteria.min_height) return false;
  if (criteria.max_height !== undefined && frame.height > criteria.max_height) return false;
  if (criteria.min_rating !== undefined && frame.rating < criteria.min_rating) return false;
  if (criteria.max_rating !== undefined && frame.rating > criteria.max_rating) return false;
  if (criteria.min_area !== undefined && frameArea(frame) < criteria.min_area) return false;
  if (criteria.max_area !== undefined && frameArea(frame) > criteria.max_area) return false;
  return true;
}

function sortValue(frame, key) {
  if (key === "area") return frameArea(frame);
  return frame[key];
}

function filterFrames(frames, criteria) {
  const selected = frames.filter((frame) => matches(frame, criteria));
  const direction = criteria.order === "desc" ? -1 : 1;
  selected.sort((left, right) => {
    const a = sortValue(left, criteria.sort);
    const b = sortValue(right, criteria.sort);
    if (a < b) return -1 * direction;
    if (a > b) return 1 * direction;
    return compareIds(left.id, right.id);
  });
  return selected.slice(0, criteria.limit);
}

function parseLeaderboard(pairs) {
  for (const key of Object.keys(pairs)) {
    if (!BOARD_KEYS.includes(key)) throw new ParseError("ARG");
  }
  const metric = pairs.metric === undefined ? "rating" : pairs.metric;
  if (!["rating", "area", "width", "height"].includes(metric)) throw new ParseError("ARG");
  const top = pairs.top === undefined ? 3 : decodeInt(pairs.top, 1, 50);
  return { metric, top };
}

function topFrames(frames, metric, top) {
  const valued = frames.map((frame) => ({ frame, value: sortValue(frame, metric) }));
  valued.sort((left, right) => {
    if (left.value !== right.value) return right.value - left.value;
    return compareIds(left.frame.id, right.frame.id);
  });
  return valued.slice(0, top).map((row, index) =>
    ({ position: index + 1, frame: row.frame, value: row.value }));
}

module.exports = { decodeVersion, parseFilter, matches, sortValue, filterFrames,
  parseLeaderboard, topFrames, compareIds };
