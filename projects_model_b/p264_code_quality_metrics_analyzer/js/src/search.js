"use strict";

const { fieldValue } = require("./domain");
const { computeScore } = require("./metrics");

function filterProjects(projects, fieldName, minimum, maximum) {
  const matched = projects.filter((project) => {
    const value = fieldValue(project, fieldName);
    return value >= minimum && value <= maximum;
  });
  return matched.sort((left, right) => {
    if (left.projectId < right.projectId) return -1;
    if (left.projectId > right.projectId) return 1;
    return 0;
  });
}

function leaderboard(projects, limit) {
  const ordered = [...projects].sort((left, right) => {
    const scoreDelta = computeScore(right) - computeScore(left);
    if (scoreDelta !== 0) return scoreDelta;
    const complexityDelta = left.complexity - right.complexity;
    if (complexityDelta !== 0) return complexityDelta;
    if (left.projectId < right.projectId) return -1;
    if (left.projectId > right.projectId) return 1;
    return 0;
  });
  return ordered.slice(0, limit);
}

module.exports = { filterProjects, leaderboard };
