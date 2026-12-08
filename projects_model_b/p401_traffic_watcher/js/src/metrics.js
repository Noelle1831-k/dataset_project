// Integer statistical rollups and canonical protocol formatting.
const { STATUSES } = require("./domain");

const STATUS_KEYS = Object.freeze({
  FREE: "free",
  BUSY: "busy",
  HEAVY: "heavy",
  GRIDLOCK: "gridlock",
});

function floorMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function nearestRank(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  const index = Math.max(0, Math.min(ordered.length - 1, rank - 1));
  return ordered[index];
}

function actionLine(verb, segment) {
  return "OK " + verb + " id=" + segment.id + " status=" + segment.status +
    " score=" + segment.score;
}

function reportEntityLine(segment) {
  return "OK REPORT id=" + segment.id + " name=" + segment.name +
    " speed=" + segment.speed + " flow=" + segment.flow +
    " occ=" + segment.occ + " score=" + segment.score +
    " status=" + segment.status;
}

function aggregateLine(segments, counts, topId) {
  const speeds = segments.map((segment) => segment.speed);
  const occupations = segments.map((segment) => segment.occ);
  const scores = segments.map((segment) => segment.score);
  const parts = ["OK REPORT", "count=" + segments.length];
  for (const status of STATUSES) {
    parts.push(STATUS_KEYS[status] + "=" + counts[status]);
  }
  parts.push("avg_speed=" + floorMean(speeds));
  parts.push("avg_occ=" + floorMean(occupations));
  parts.push("avg_score=" + floorMean(scores));
  parts.push("median_speed=" + lowerMedian(speeds));
  parts.push("p90_score=" + nearestRank(scores, 90));
  parts.push("top_id=" + topId);
  return parts.join(" ");
}

function filterHeader(total) {
  return "OK FILTER count=" + total;
}

function filterRow(segment) {
  return "ROW id=" + segment.id + " score=" + segment.score +
    " status=" + segment.status + " speed=" + segment.speed +
    " occ=" + segment.occ;
}

function leaderboardHeader(total) {
  return "OK LEADERBOARD count=" + total;
}

function leaderboardRow(rank, segment) {
  return "RANK rank=" + rank + " id=" + segment.id + " score=" +
    segment.score + " status=" + segment.status;
}

module.exports = {
  floorMean,
  lowerMedian,
  nearestRank,
  actionLine,
  reportEntityLine,
  aggregateLine,
  filterHeader,
  filterRow,
  leaderboardHeader,
  leaderboardRow,
};
