"use strict";

const { PROGRESS_MAX, deriveStatus, riskScore } = require("./domain");
const { CliError, decodeEnum, decodeInt, decodePairs } = require("./lexer");

const FILTER_KEYS = ["status", "min_progress", "max_spend", "sort", "desc", "top"];
const STATUSES = ["healthy", "watch", "critical", "done"];
const SORTS = ["id", "progress", "spend", "risk"];

function parseFilter(tokens) {
  if (tokens.length > 6) {
    throw new CliError("FILTER_ARG");
  }
  const pairs = decodePairs(tokens, FILTER_KEYS);
  const spec = {
    status: null,
    minProgress: 0,
    maxSpend: 1000000000000000,
    sort: "id",
    desc: false,
    top: 200,
  };
  if (pairs.status !== undefined) {
    spec.status = decodeEnum(pairs.status, STATUSES);
  }
  if (pairs.min_progress !== undefined) {
    spec.minProgress = decodeInt(pairs.min_progress, 0, PROGRESS_MAX);
  }
  if (pairs.max_spend !== undefined) {
    spec.maxSpend = decodeInt(pairs.max_spend, 0, 1000000000000000);
  }
  if (pairs.sort !== undefined) {
    spec.sort = decodeEnum(pairs.sort, SORTS);
  }
  if (pairs.desc !== undefined) {
    spec.desc = decodeInt(pairs.desc, 0, 1) === 1;
  }
  if (pairs.top !== undefined) {
    spec.top = decodeInt(pairs.top, 1, 200);
  }
  return spec;
}

function metricValue(project, metric) {
  if (metric === "progress") {
    return project.progress;
  }
  if (metric === "spend") {
    return project.spent;
  }
  if (metric === "risk") {
    return riskScore(project);
  }
  return 0;
}

function byId(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function filterProjects(projects, spec) {
  const selected = projects.filter((project) => {
    if (spec.status !== null && deriveStatus(project) !== spec.status) {
      return false;
    }
    if (project.progress < spec.minProgress) {
      return false;
    }
    if (project.spent > spec.maxSpend) {
      return false;
    }
    return true;
  });
  selected.sort(byId);
  if (spec.sort === "id") {
    selected.sort((left, right) => (spec.desc ? byId(right, left) : byId(left, right)));
  } else {
    selected.sort((left, right) => {
      const lhs = metricValue(left, spec.sort);
      const rhs = metricValue(right, spec.sort);
      return spec.desc ? rhs - lhs : lhs - rhs;
    });
  }
  return selected.slice(0, spec.top);
}

function leaderboard(projects, metric, top) {
  const ranked = projects.slice();
  ranked.sort(byId);
  ranked.sort((left, right) => metricValue(right, metric) - metricValue(left, metric));
  return ranked.slice(0, top);
}

module.exports = { parseFilter, metricValue, filterProjects, leaderboard };
