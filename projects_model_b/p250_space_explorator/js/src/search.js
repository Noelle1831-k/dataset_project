"use strict";

const lexer = require("./lexer");

const SORT_KEYS = ["id", "orbit", "mass", "hazard"];
const KEY_FIELDS = ["kind", "min_orbit", "max_orbit", "min_hazard", "sort", "desc", "limit"];
const DEFAULT_LIMIT = 50;

function sortValue(body, key) {
  if (key === "orbit") {
    return body.orbit;
  }
  if (key === "mass") {
    return body.mass;
  }
  if (key === "hazard") {
    return body.hazard;
  }
  return body.bodyId;
}

function compareValues(left, right) {
  if (typeof left === "string" || typeof right === "string") {
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return 0;
  }
  return left - right;
}

function parseFilter(args) {
  const spec = {
    kind: null,
    minOrbit: 0,
    maxOrbit: 100000,
    minHazard: 0,
    sort: "id",
    desc: 0,
    limit: DEFAULT_LIMIT
  };
  for (let i = 0; i < args.length; i += 1) {
    const token = args[i];
    const marks = token.split("=").length - 1;
    if (marks !== 1) {
      throw new lexer.ProtocolError("ERR SYNTAX");
    }
    const pair = token.split("=");
    const key = pair[0];
    const raw = pair[1];
    if (!KEY_FIELDS.includes(key)) {
      throw new lexer.ProtocolError("ERR BAD_FIELD");
    }
    if (key === "kind") {
      spec.kind = lexer.decodeKind(raw);
    } else if (key === "sort") {
      if (!SORT_KEYS.includes(raw)) {
        throw new lexer.ProtocolError("ERR BAD_VALUE");
      }
      spec.sort = raw;
    } else if (key === "desc") {
      spec.desc = lexer.decodeFlag(raw);
    } else if (key === "limit") {
      spec.limit = lexer.decodeInt(raw, 0, 50);
    } else if (key === "min_orbit") {
      spec.minOrbit = lexer.decodeInt(raw, 0, 100000);
    } else if (key === "max_orbit") {
      spec.maxOrbit = lexer.decodeInt(raw, 0, 100000);
    } else {
      spec.minHazard = lexer.decodeInt(raw, 0, 100);
    }
  }
  if (spec.minOrbit > spec.maxOrbit) {
    throw new lexer.ProtocolError("ERR BAD_ARG");
  }
  return spec;
}

function matches(body, spec) {
  if (spec.kind !== null && body.kind !== spec.kind) {
    return false;
  }
  if (body.orbit < spec.minOrbit || body.orbit > spec.maxOrbit) {
    return false;
  }
  if (body.hazard < spec.minHazard) {
    return false;
  }
  return true;
}

function runFilter(registry, args) {
  let spec;
  try {
    spec = parseFilter(args);
  } catch (err) {
    return [err.code || "ERR SYNTAX"];
  }
  const rows = registry.values().filter((body) => matches(body, spec));
  const matched = rows.length;
  rows.sort((a, b) => compareValues(a.bodyId, b.bodyId));
  const sign = spec.desc === 1 ? -1 : 1;
  rows.sort((a, b) => sign * compareValues(sortValue(a, spec.sort), sortValue(b, spec.sort)));
  const limited = rows.slice(0, spec.limit);
  const lines = ["FILTER " + matched + " " + limited.length];
  for (let i = 0; i < limited.length; i += 1) {
    lines.push(limited[i].row());
  }
  return lines;
}

function runLeaderboard(registry, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR SYNTAX"];
  }
  let top;
  try {
    top = lexer.decodeInt(args[0], 1, 25);
  } catch (err) {
    return [err.code];
  }
  let kind = null;
  if (args.length === 2) {
    const pair = args[1].split("=");
    if (args[1].split("=").length - 1 !== 1) {
      return ["ERR SYNTAX"];
    }
    if (pair[0] !== "kind") {
      return ["ERR BAD_FIELD"];
    }
    try {
      kind = lexer.decodeKind(pair[1]);
    } catch (err) {
      return [err.code];
    }
  }
  let candidates = registry.values();
  if (kind !== null) {
    candidates = candidates.filter((body) => body.kind === kind);
  }
  candidates.sort((a, b) => compareValues(a.bodyId, b.bodyId));
  candidates.sort((a, b) => b.score() - a.score());
  const lines = [];
  const picked = candidates.slice(0, top);
  for (let i = 0; i < picked.length; i += 1) {
    lines.push("RANK " + (i + 1) + " " + picked[i].bodyId + " " + picked[i].score());
  }
  return lines;
}

module.exports = { parseFilter, runFilter, runLeaderboard };
