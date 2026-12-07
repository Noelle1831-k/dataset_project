// Domain entities, labels, transitions, and invariant-preserving builders.
const KINDS = ["BOARD", "CARD", "TOKEN", "TILE", "DIE"];
const STATUSES = ["DRAFT", "REVIEW", "APPROVED", "ARCHIVED"];
const TRANSITIONS = {
  DRAFT: ["REVIEW"],
  REVIEW: ["DRAFT", "APPROVED"],
  APPROVED: ["ARCHIVED"],
  ARCHIVED: [],
};

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function bounded(value, low, high) {
  if (!Number.isInteger(value) || value < low || value > high) {
    throw new DomainError("BAD_ARG");
  }
  return value;
}

function canonical(value, choices) {
  if (typeof value !== "string" || !choices.includes(value)) {
    throw new DomainError("BAD_ARG");
  }
  return value;
}

function buildAsset(id, fields) {
  const kind = canonical(fields.kind, KINDS);
  const palette = bounded(fields.palette, 0, 255);
  const complexity = bounded(fields.complexity, 1, 100);
  const score = bounded(fields.score, 0, 1000);
  const status = fields.status === undefined ? "DRAFT" : canonical(fields.status, STATUSES);
  return { id, kind, palette, complexity, score, status, rev: 1 };
}

function snapshot(asset) {
  return { ...asset };
}

function applyUpdate(asset, fields) {
  const updated = { ...asset };
  if ("kind" in fields) {
    throw new DomainError("BAD_ARG");
  }
  if ("palette" in fields) updated.palette = bounded(fields.palette, 0, 255);
  if ("complexity" in fields) updated.complexity = bounded(fields.complexity, 1, 100);
  if ("score" in fields) updated.score = bounded(fields.score, 0, 1000);
  if ("status" in fields) {
    const target = canonical(fields.status, STATUSES);
    if (target !== asset.status && !TRANSITIONS[asset.status].includes(target)) {
      throw new DomainError("STATE");
    }
    updated.status = target;
  }
  updated.rev = asset.rev + 1;
  return updated;
}

function alertWeight(asset) {
  let total = 0;
  if (asset.score < 250) total += 1;
  if (asset.complexity >= 90) total += 1;
  return total;
}

module.exports = { KINDS, STATUSES, TRANSITIONS, DomainError, canonical, buildAsset, snapshot, applyUpdate, alertWeight };
