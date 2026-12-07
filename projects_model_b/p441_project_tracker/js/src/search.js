"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const registryModule = require("./registry");

const SORT_KEYS = ["id", "budget", "progress", "due", "risk"];
const MAX_LIMIT = 1000;

function compareNumbers(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function matchProject(project, status, owner, minBudget, maxProgress) {
  if (status !== null && project.status !== status) {
    return false;
  }
  if (owner !== null && project.owner !== owner) {
    return false;
  }
  if (minBudget !== null && project.budget < minBudget) {
    return false;
  }
  if (maxProgress !== null && project.progress > maxProgress) {
    return false;
  }
  return true;
}

function sortProjects(projects, sortKey, descending) {
  const ordered = projects.slice().sort((a, b) =>
    registryModule.compareIds(a.pid, b.pid));
  const direction = descending ? -1 : 1;
  if (sortKey === "budget") {
    ordered.sort((a, b) => direction * compareNumbers(a.budget, b.budget));
  } else if (sortKey === "progress") {
    ordered.sort((a, b) => direction * compareNumbers(a.progress, b.progress));
  } else if (sortKey === "due") {
    ordered.sort((a, b) => direction * compareNumbers(a.due, b.due));
  } else if (sortKey === "risk") {
    ordered.sort((a, b) => direction * compareNumbers(domain.riskOf(a), domain.riskOf(b)));
  } else if (descending) {
    ordered.sort((a, b) => -registryModule.compareIds(a.pid, b.pid));
  }
  return ordered;
}

function applyFilter(registry, args) {
  const error = lexer.requireKeys(args, [],
    ["status", "owner", "min_budget", "max_progress", "sort", "order", "limit"]);
  if (error) {
    return { error, lines: [] };
  }
  let status = null;
  if (Object.prototype.hasOwnProperty.call(args, "status")) {
    status = args.status;
    if (!domain.STATUSES.includes(status)) {
      return { error: "BAD_STATUS", lines: [] };
    }
  }
  let owner = null;
  if (Object.prototype.hasOwnProperty.call(args, "owner")) {
    owner = lexer.parseWord(args.owner, 32);
    if (owner === null) {
      return { error: "BAD_OWNER", lines: [] };
    }
  }
  let minBudget = null;
  if (Object.prototype.hasOwnProperty.call(args, "min_budget")) {
    minBudget = lexer.parseInteger(args.min_budget, 0, 100000000);
    if (minBudget === null) {
      return { error: "BAD_BUDGET", lines: [] };
    }
  }
  let maxProgress = null;
  if (Object.prototype.hasOwnProperty.call(args, "max_progress")) {
    maxProgress = lexer.parseInteger(args.max_progress, 0, 100);
    if (maxProgress === null) {
      return { error: "BAD_PROGRESS", lines: [] };
    }
  }
  const sortKey = Object.prototype.hasOwnProperty.call(args, "sort") ? args.sort : "id";
  if (!SORT_KEYS.includes(sortKey)) {
    return { error: "BAD_SORT", lines: [] };
  }
  const order = Object.prototype.hasOwnProperty.call(args, "order") ? args.order : "asc";
  if (order !== "asc" && order !== "desc") {
    return { error: "BAD_ORDER", lines: [] };
  }
  let limit = MAX_LIMIT;
  if (Object.prototype.hasOwnProperty.call(args, "limit")) {
    limit = lexer.parseInteger(args.limit, 0, MAX_LIMIT);
    if (limit === null) {
      return { error: "BAD_LIMIT", lines: [] };
    }
  }
  const selected = registry.allProjects().filter((project) =>
    matchProject(project, status, owner, minBudget, maxProgress));
  const ranked = sortProjects(selected, sortKey, order === "desc").slice(0, limit);
  const lines = ["COUNT n=" + ranked.length];
  for (const project of ranked) {
    lines.push(domain.renderProject(project));
  }
  return { error: null, lines };
}

module.exports = { matchProject, sortProjects, applyFilter, SORT_KEYS, MAX_LIMIT };
