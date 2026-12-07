"use strict";

const { MODE_SET } = require("./domain.js");
const { parseUint } = require("./lexer.js");

const SORT_FIELDS = ["id", "minutes", "km", "cost", "safety", "mode"];

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function comparePath(left, right) {
  const shared = Math.min(left.length, right.length);
  for (let index = 0; index < shared; index += 1) {
    const order = compareText(left[index], right[index]);
    if (order !== 0) {
      return order;
    }
  }
  return left.length - right.length;
}

function compareLabel(left, right) {
  if (left.minutes !== right.minutes) {
    return left.minutes < right.minutes ? -1 : 1;
  }
  if (left.hops !== right.hops) {
    return left.hops < right.hops ? -1 : 1;
  }
  return comparePath(left.path, right.path);
}

function routeValue(route, field) {
  if (field === "id") {
    return route.id;
  }
  return route[field];
}

function filterRoutes(routes, query) {
  let mode = null;
  if (query.mode !== undefined) {
    mode = query.mode.toUpperCase();
    if (!mode || !MODE_SET.has(mode)) {
      return { matched: 0, shown: [], error: mode ? "ERR MODE" : "ERR ARG" };
    }
  }
  let maxMinutes = null;
  if (query.max_minutes !== undefined) {
    maxMinutes = parseUint(query.max_minutes, 0, 1440);
    if (maxMinutes === null) {
      return { matched: 0, shown: [], error: "ERR BOUNDS" };
    }
  }
  let minSafety = null;
  if (query.min_safety !== undefined) {
    minSafety = parseUint(query.min_safety, 0, 100);
    if (minSafety === null) {
      return { matched: 0, shown: [], error: "ERR BOUNDS" };
    }
  }
  const sortField = (query.sort || "id").toLowerCase();
  if (!SORT_FIELDS.includes(sortField)) {
    return { matched: 0, shown: [], error: "ERR FIELD" };
  }
  let limit = null;
  if (query.limit !== undefined) {
    limit = parseUint(query.limit, 1, 100);
    if (limit === null) {
      return { matched: 0, shown: [], error: "ERR BOUNDS" };
    }
  }

  const matches = Array.from(routes.values()).filter((route) => {
    if (mode !== null && route.mode !== mode) {
      return false;
    }
    if (maxMinutes !== null && route.minutes > maxMinutes) {
      return false;
    }
    if (minSafety !== null && route.safety < minSafety) {
      return false;
    }
    return true;
  });
  matches.sort((left, right) => {
    const leftValue = routeValue(left, sortField);
    const rightValue = routeValue(right, sortField);
    if (typeof leftValue === "number") {
      if (leftValue !== rightValue) {
        return leftValue - rightValue;
      }
    } else {
      const order = compareText(leftValue, rightValue);
      if (order !== 0) {
        return order;
      }
    }
    return compareText(left.id, right.id);
  });
  const shown = limit === null ? matches : matches.slice(0, limit);
  return { matched: matches.length, shown, error: null };
}

function planPath(routes, src, dst, mode = null) {
  const nodes = new Set();
  for (const route of routes.values()) {
    nodes.add(route.src);
    nodes.add(route.dst);
  }
  if (!nodes.has(src) || !nodes.has(dst)) {
    return { legs: [], error: "ERR NO_ROUTE" };
  }
  const best = new Map();
  best.set(src, { minutes: 0, hops: 0, path: [] });
  const ordered = Array.from(routes.values()).sort((a, b) => compareText(a.id, b.id));
  for (let pass = 0; pass < Math.max(0, nodes.size - 1); pass += 1) {
    let changed = false;
    for (const route of ordered) {
      if (mode !== null && route.mode !== mode) {
        continue;
      }
      const base = best.get(route.src);
      if (!base) {
        continue;
      }
      const candidate = {
        minutes: base.minutes + route.minutes,
        hops: base.hops + 1,
        path: base.path.concat([route.id]),
      };
      const current = best.get(route.dst);
      if (!current || compareLabel(candidate, current) < 0) {
        best.set(route.dst, candidate);
        changed = true;
      }
    }
    if (!changed) {
      break;
    }
  }
  const label = best.get(dst);
  if (!label || label.minutes <= 0) {
    return { legs: [], error: "ERR NO_ROUTE" };
  }
  const legs = label.path.map((id) => routes.get(id));
  return { legs, error: null };
}

module.exports = { filterRoutes, planPath, compareText, comparePath };
