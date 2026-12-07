"use strict";

const { MAX_BORDER, MAX_SIDE, ROTATIONS, EngineError, placementArea } = require("./domain");
const { decodeUint } = require("./lexer");

const SORT_KEYS = ["id", "area", "x", "y"];

function parseFilter(tokens) {
  const spec = {
    minW: null,
    maxW: null,
    rot: null,
    borderMin: null,
    borderMax: null,
    sort: "id",
    limit: 0,
  };
  const seen = new Set();
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || parts[0].length === 0) {
      throw new EngineError("SYNTAX");
    }
    const key = parts[0];
    const text = parts[1];
    if (seen.has(key)) {
      throw new EngineError("ARG");
    }
    seen.add(key);
    if (key === "sort") {
      if (!SORT_KEYS.includes(text)) {
        throw new EngineError("ARG");
      }
      spec.sort = text;
    } else if (key === "min_w" || key === "max_w") {
      const value = decodeUint(text, key, MAX_SIDE);
      if (key === "min_w") {
        spec.minW = value;
      } else {
        spec.maxW = value;
      }
    } else if (key === "rot") {
      const value = decodeUint(text, key, 270);
      if (!ROTATIONS.includes(value)) {
        throw new EngineError("ARG");
      }
      spec.rot = value;
    } else if (key === "border_min" || key === "border_max") {
      const value = decodeUint(text, key, MAX_BORDER);
      if (key === "border_min") {
        spec.borderMin = value;
      } else {
        spec.borderMax = value;
      }
    } else if (key === "limit") {
      spec.limit = decodeUint(text, key, 1000000);
    } else {
      throw new EngineError("ARG");
    }
  }
  if (spec.minW !== null && spec.maxW !== null && spec.minW > spec.maxW) {
    throw new EngineError("ARG");
  }
  if (spec.borderMin !== null && spec.borderMax !== null && spec.borderMin > spec.borderMax) {
    throw new EngineError("ARG");
  }
  return spec;
}

function matches(placement, spec) {
  if (spec.minW !== null && placement.w < spec.minW) {
    return false;
  }
  if (spec.maxW !== null && placement.w > spec.maxW) {
    return false;
  }
  if (spec.rot !== null && placement.rotation !== spec.rot) {
    return false;
  }
  if (spec.borderMin !== null && placement.border < spec.borderMin) {
    return false;
  }
  if (spec.borderMax !== null && placement.border > spec.borderMax) {
    return false;
  }
  return true;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function comparePlacements(left, right, sortName) {
  if (sortName === "area") {
    const difference = placementArea(right) - placementArea(left);
    if (difference !== 0) {
      return difference;
    }
  }
  if (sortName === "x" || sortName === "area") {
    if (left.x !== right.x) {
      return left.x - right.x;
    }
    if (left.y !== right.y) {
      return left.y - right.y;
    }
    return compareIds(left.imageId, right.imageId);
  }
  if (sortName === "y") {
    if (left.y !== right.y) {
      return left.y - right.y;
    }
    if (left.x !== right.x) {
      return left.x - right.x;
    }
    return compareIds(left.imageId, right.imageId);
  }
  return compareIds(left.imageId, right.imageId);
}

function selectPlacements(canvas, spec) {
  const identifiers = Array.from(canvas.placements.keys()).sort();
  const chosen = [];
  for (const imageId of identifiers) {
    const placement = canvas.placements.get(imageId);
    if (matches(placement, spec)) {
      chosen.push(placement);
    }
  }
  chosen.sort((left, right) => comparePlacements(left, right, spec.sort));
  if (spec.limit > 0) {
    return chosen.slice(0, spec.limit);
  }
  return chosen;
}

module.exports = { SORT_KEYS, parseFilter, matches, comparePlacements, selectPlacements };
