"use strict";

const { PAUSED, masteryBps, progressBps } = require("./domain");
const { parseDirection, parseSort, toInt } = require("./lexer");

function buildQuery(options) {
  const query = { status: null, minMinutes: null, maxMinutes: null,
    sort: "id", dir: "asc" };
  for (const [key, value] of Object.entries(options)) {
    if (key === "status") {
      if (value !== "active" && value !== PAUSED) {
        return undefined;
      }
      query.status = value;
    } else if (key === "min_minutes" || key === "max_minutes") {
      const number = toInt(value, 0, 1000000000);
      if (number === undefined) {
        return undefined;
      }
      query[key === "min_minutes" ? "minMinutes" : "maxMinutes"] = number;
    } else if (key === "sort") {
      const sort = parseSort(value);
      if (sort === undefined) {
        return undefined;
      }
      query.sort = sort;
    } else if (key === "dir") {
      const direction = parseDirection(value);
      if (direction === undefined) {
        return undefined;
      }
      query.dir = direction;
    } else {
      return undefined;
    }
  }
  return query;
}

function matches(learner, query) {
  if (query.status !== null && learner.status !== query.status) {
    return false;
  }
  if (query.minMinutes !== null && learner.minutes < query.minMinutes) {
    return false;
  }
  if (query.maxMinutes !== null && learner.minutes > query.maxMinutes) {
    return false;
  }
  return true;
}

function sortValue(learner, key) {
  if (key === "minutes") {
    return learner.minutes;
  }
  if (key === "vocab") {
    return learner.vocab;
  }
  if (key === "grammar") {
    return learner.grammar;
  }
  if (key === "progress") {
    return progressBps(learner);
  }
  return learner.learnerId;
}

function compareIds(left, right) {
  if (left.learnerId < right.learnerId) {
    return -1;
  }
  if (left.learnerId > right.learnerId) {
    return 1;
  }
  return 0;
}

function sortRows(rows, key, direction) {
  const reverse = direction === "desc";
  if (key === "id") {
    return rows.slice().sort((a, b) => (reverse ? -compareIds(a, b) : compareIds(a, b)));
  }
  const ordered = rows.slice().sort(compareIds);
  return ordered.sort((a, b) => {
    const delta = sortValue(a, key) - sortValue(b, key);
    return (reverse ? -delta : delta) || compareIds(a, b);
  });
}

function selectRows(rows, query) {
  const chosen = rows.filter((row) => matches(row, query));
  return sortRows(chosen, query.sort, query.dir);
}

function metricValue(learner, metric) {
  if (metric === "minutes") {
    return learner.minutes;
  }
  if (metric === "vocab") {
    return learner.vocab;
  }
  if (metric === "grammar") {
    return learner.grammar;
  }
  return masteryBps(learner);
}

function leaderboard(rows, metric, limit) {
  const ranked = rows.slice().sort((a, b) => {
    const delta = metricValue(b, metric) - metricValue(a, metric);
    return delta || compareIds(a, b);
  });
  return ranked.slice(0, limit);
}

module.exports = { buildQuery, matches, sortValue, compareIds, sortRows,
  selectRows, metricValue, leaderboard };
