"use strict";

const domain = require("./domain");
const registryModule = require("./registry");

function totalAndStatus(project) {
  const total = domain.estimate(project).total;
  return { total, status: domain.statusFor(total) };
}

function matches(project, filters) {
  const view = totalAndStatus(project);
  if (Object.prototype.hasOwnProperty.call(filters, "status")) {
    if (view.status !== filters.status.toUpperCase()) {
      return false;
    }
  }
  if (Object.prototype.hasOwnProperty.call(filters, "min_total")) {
    if (view.total < filters.min_total) {
      return false;
    }
  }
  if (Object.prototype.hasOwnProperty.call(filters, "max_total")) {
    if (view.total > filters.max_total) {
      return false;
    }
  }
  if (Object.prototype.hasOwnProperty.call(filters, "min_team")) {
    if (project.team < filters.min_team) {
      return false;
    }
  }
  if (Object.prototype.hasOwnProperty.call(filters, "max_team")) {
    if (project.team > filters.max_team) {
      return false;
    }
  }
  return true;
}

function filterProjects(projects, filters) {
  const selected = projects
    .filter((project) => matches(project, filters))
    .sort((left, right) => registryModule.compareText(left.ident, right.ident));
  const lines = [`OK FILTER count=${selected.length}`];
  for (const project of selected) {
    const view = totalAndStatus(project);
    lines.push(`ITEM id=${project.ident} total=${view.total} status=${view.status}`);
  }
  return lines;
}

function leaderboard(projects, limit) {
  const ranked = [...projects].sort((left, right) => {
    const difference = totalAndStatus(right).total - totalAndStatus(left).total;
    return difference !== 0 ? difference : registryModule.compareText(left.ident, right.ident);
  });
  const chosen = ranked.slice(0, limit);
  const lines = [`OK LEADERBOARD count=${chosen.length}`];
  let rank = 1;
  while (rank <= chosen.length) {
    const project = chosen[rank - 1];
    lines.push(`RANK ${rank} id=${project.ident} total=${totalAndStatus(project).total}`);
    rank += 1;
  }
  return lines;
}

module.exports = { matches, filterProjects, leaderboard };
