"use strict";

const { KNOWN_STATUSES } = require("./domain");
const { lexError } = require("./lexer");
const { computeScore, formatResult, formatRow } = require("./metrics");

function resolveStatus(raw) {
  const upper = raw.toUpperCase();
  if (upper === "ALL") {
    return null;
  }
  if (!KNOWN_STATUSES.includes(upper)) {
    throw lexError("ARG");
  }
  return upper;
}

function matches(workspace, minScore, statusFilter) {
  if (computeScore(workspace) < minScore) {
    return false;
  }
  if (statusFilter !== null && workspace.status !== statusFilter) {
    return false;
  }
  return true;
}

function rank(workspaces) {
  const decorated = workspaces.map((workspace) => ({
    score: computeScore(workspace),
    workspace,
  }));
  decorated.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.workspace.eid < right.workspace.eid) {
      return -1;
    }
    if (left.workspace.eid > right.workspace.eid) {
      return 1;
    }
    return 0;
  });
  return decorated;
}

function topK(decorated, limit) {
  if (limit === null || limit >= decorated.length) {
    return decorated;
  }
  return decorated.slice(0, limit);
}

function runFilter(registry, minScore, statusFilter, limit) {
  const selected = [];
  for (const workspace of registry.allSorted()) {
    if (matches(workspace, minScore, statusFilter)) {
      selected.push(workspace);
    }
  }
  const decorated = topK(rank(selected), limit);
  const lines = [formatResult(decorated.map((entry) => entry.workspace))];
  let position = 0;
  while (position < decorated.length) {
    lines.push(formatRow(position + 1, decorated[position].workspace));
    position += 1;
  }
  return lines;
}

module.exports = { resolveStatus, matches, rank, topK, runFilter };
