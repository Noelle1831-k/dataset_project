"use strict";

const { entityScore, entitySpan, intervals, parseRoot } = require("./domain");
const { boundedInt, lowerArg, requireKeys, textArg, CommandError } = require("./lexer");

function readScaleFilter(params) {
  if (params.scale === undefined) {
    return null;
  }
  const scale = lowerArg(params, "scale");
  intervals(scale);
  return scale;
}

function readRootFilter(params) {
  if (params.root === undefined) {
    return null;
  }
  return parseRoot(textArg(params, "root"));
}

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function filterEntities(registry, params) {
  requireKeys(params, ["scale", "root", "min_span", "max_span"]);
  const scale = readScaleFilter(params);
  const root = readRootFilter(params);
  const low = boundedInt(params, "min_span", 0, 11, 0);
  const high = boundedInt(params, "max_span", 0, 11, 11);
  if (low > high) {
    throw new CommandError("RANGE");
  }
  const result = [];
  for (const entity of registry.byScale(scale)) {
    const span = entitySpan(entity);
    if (root !== null && entity.root !== root) {
      continue;
    }
    if (span < low || span > high) {
      continue;
    }
    result.push(entity);
  }
  return result.sort(compareIds);
}

function rankEntities(registry, params) {
  requireKeys(params, ["scale", "root", "limit"]);
  const scale = readScaleFilter(params);
  const root = readRootFilter(params);
  const limit = boundedInt(params, "limit", 1, 20, 5);
  const matches = [];
  for (const entity of registry.byScale(scale)) {
    if (root !== null && entity.root !== root) {
      continue;
    }
    matches.push(entity);
  }
  matches.sort((left, right) => {
    const byScore = entityScore(right) - entityScore(left);
    return byScore !== 0 ? byScore : compareIds(left, right);
  });
  return { matches, top: matches.slice(0, limit), limit };
}

module.exports = { filterEntities, rankEntities };
