// Predicate filtering and deterministic top-K ranking.
const { ensureKeys, decodeInt } = require("./lexer");
const { isStatus } = require("./domain");
const {
  filterHeader,
  filterRow,
  leaderboardHeader,
  leaderboardRow,
} = require("./metrics");

const FILTER_KEYS = new Set([
  "status", "min_speed", "max_speed", "min_occ", "max_occ", "limit",
]);
const LEADERBOARD_KEYS = new Set(["top"]);

function orderedSegments(segments) {
  return segments.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
}

function filterSegments(registry, params) {
  ensureKeys(params, FILTER_KEYS);
  let status = params.status;
  if (status !== undefined) {
    status = status.toUpperCase();
    if (!isStatus(status)) {
      throw Object.assign(new Error("ARG"), { code: "ARG" });
    }
  }
  const minSpeed = decodeInt(params, "min_speed", null, 0, 200, false);
  const maxSpeed = decodeInt(params, "max_speed", null, 0, 200, false);
  const minOcc = decodeInt(params, "min_occ", null, 0, 10000, false);
  const maxOcc = decodeInt(params, "max_occ", null, 0, 10000, false);
  if (minSpeed !== null && maxSpeed !== null && minSpeed > maxSpeed) {
    throw Object.assign(new Error("ARG"), { code: "ARG" });
  }
  if (minOcc !== null && maxOcc !== null && minOcc > maxOcc) {
    throw Object.assign(new Error("ARG"), { code: "ARG" });
  }
  const limit = decodeInt(params, "limit", 20, 1, 20, false);
  const matches = [];
  for (const segment of registry.allSegments()) {
    if (status !== undefined && segment.status !== status) {
      continue;
    }
    if (minSpeed !== null && segment.speed < minSpeed) {
      continue;
    }
    if (maxSpeed !== null && segment.speed > maxSpeed) {
      continue;
    }
    if (minOcc !== null && segment.occ < minOcc) {
      continue;
    }
    if (maxOcc !== null && segment.occ > maxOcc) {
      continue;
    }
    matches.push(segment);
  }
  const selected = orderedSegments(matches).slice(0, limit);
  const lines = [filterHeader(matches.length)];
  for (const segment of selected) {
    lines.push(filterRow(segment));
  }
  return { ok: true, lines };
}

function evaluateLeaderboard(registry, params) {
  ensureKeys(params, LEADERBOARD_KEYS);
  const top = decodeInt(params, "top", 5, 1, 20, false);
  const allSegments = registry.allSegments();
  const selected = orderedSegments(allSegments).slice(0, top);
  const lines = [leaderboardHeader(allSegments.length)];
  selected.forEach((segment, index) => {
    lines.push(leaderboardRow(index + 1, segment));
  });
  return { ok: true, lines };
}

module.exports = { orderedSegments, filterSegments, evaluateLeaderboard };
