"use strict";

const { lexError } = require("./lexer");

const STATUS_OPEN = "OPEN";
const STATUS_REVIEW = "REVIEW";
const STATUS_MERGED = "MERGED";
const KNOWN_STATUSES = [STATUS_OPEN, STATUS_REVIEW, STATUS_MERGED];

const MIN_LINES = 0;
const MAX_LINES = 200000;
const MIN_PRIORITY = 1;
const MAX_PRIORITY = 5;
const MAX_CONFLICTS = 1000;

function buildWorkspace(eid, owner, lines, priority) {
  return {
    eid,
    owner,
    lines,
    priority,
    reviewed: 0,
    conflicts: 0,
    status: STATUS_OPEN,
    rev: 1,
  };
}

function coverageBp(workspace) {
  if (workspace.lines <= 0) {
    return 0;
  }
  return Math.floor((workspace.reviewed * 10000) / workspace.lines);
}

function applyReview(workspace, amount) {
  if (workspace.lines === 0) {
    throw lexError("EMPTY");
  }
  if (workspace.status === STATUS_MERGED) {
    throw lexError("STATUS");
  }
  const reviewed = Math.min(workspace.lines, workspace.reviewed + amount);
  const status = reviewed > 0 ? STATUS_REVIEW : workspace.status;
  return Object.assign({}, workspace, { reviewed, status, rev: workspace.rev + 1 });
}

function applyConflict(workspace, delta) {
  if (workspace.status === STATUS_MERGED) {
    throw lexError("STATUS");
  }
  const conflicts = workspace.conflicts + delta;
  if (conflicts < 0 || conflicts > MAX_CONFLICTS) {
    throw lexError("RANGE");
  }
  return Object.assign({}, workspace, { conflicts, rev: workspace.rev + 1 });
}

function mergeable(workspace) {
  if (workspace.lines === 0 || workspace.conflicts !== 0) {
    return false;
  }
  return workspace.reviewed >= workspace.lines;
}

module.exports = {
  STATUS_OPEN,
  STATUS_REVIEW,
  STATUS_MERGED,
  KNOWN_STATUSES,
  MIN_LINES,
  MAX_LINES,
  MIN_PRIORITY,
  MAX_PRIORITY,
  MAX_CONFLICTS,
  buildWorkspace,
  coverageBp,
  applyReview,
  applyConflict,
  mergeable,
};
