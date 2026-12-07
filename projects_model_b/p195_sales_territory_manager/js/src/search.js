"use strict";

// Predicate parsing, stable multi-key ordering and top-limit selection.
const {
  parseUint, parseEnum, normalizeRegion, validIdent,
  STATUS_VALUES, SORT_VALUES, ORDER_VALUES,
} = require("./lexer");
const { territoryScore } = require("./domain");

const FILTER_KEYS = [
  "region", "rep", "status", "min_potential", "max_potential",
  "min_score", "max_score", "sort", "order", "limit",
];

function parseFilter(args) {
  const spec = {
    region: null, rep: null, status: "active",
    minPotential: null, maxPotential: null,
    minScore: null, maxScore: null,
    sort: "id", order: "asc", limit: 0,
  };
  const seen = new Set();
  for (const token of args) {
    if (token.split("=").length !== 2) {
      return null;
    }
    const cut = token.indexOf("=");
    const key = token.slice(0, cut).toLowerCase();
    const value = token.slice(cut + 1);
    if (!FILTER_KEYS.includes(key) || seen.has(key)) {
      return null;
    }
    seen.add(key);
    if (key === "region") {
      spec.region = normalizeRegion(value);
      if (spec.region === null) {
        return null;
      }
    } else if (key === "rep") {
      if (!validIdent(value)) {
        return null;
      }
      spec.rep = value;
    } else if (key === "status") {
      spec.status = parseEnum(value, STATUS_VALUES.concat("all"));
      if (spec.status === null) {
        return null;
      }
    } else if (key === "sort" || key === "order") {
      const allowed = key === "sort" ? SORT_VALUES : ORDER_VALUES;
      spec[key] = parseEnum(value, allowed);
      if (spec[key] === null) {
        return null;
      }
    } else {
      const number = parseUint(value);
      if (number === null || (key === "limit" && number > 200)) {
        return null;
      }
      const field = {
        min_potential: "minPotential", max_potential: "maxPotential",
        min_score: "minScore", max_score: "maxScore", limit: "limit",
      }[key];
      spec[field] = number;
    }
  }
  if (spec.minPotential !== null && spec.maxPotential !== null &&
      spec.minPotential > spec.maxPotential) {
    return null;
  }
  if (spec.minScore !== null && spec.maxScore !== null && spec.minScore > spec.maxScore) {
    return null;
  }
  return spec;
}

function matches(territory, spec) {
  if (spec.region !== null && territory.region !== spec.region) {
    return false;
  }
  if (spec.rep !== null && territory.repId !== spec.rep) {
    return false;
  }
  if (spec.status !== "all" && territory.status !== spec.status) {
    return false;
  }
  const score = territoryScore(territory);
  if (spec.minPotential !== null && territory.potential < spec.minPotential) {
    return false;
  }
  if (spec.maxPotential !== null && territory.potential > spec.maxPotential) {
    return false;
  }
  if (spec.minScore !== null && score < spec.minScore) {
    return false;
  }
  if (spec.maxScore !== null && score > spec.maxScore) {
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

function primaryValue(territory, sort) {
  if (sort === "potential") {
    return territory.potential;
  }
  if (sort === "target") {
    return territory.target;
  }
  if (sort === "actual") {
    return territory.actual;
  }
  return territoryScore(territory);
}

function select(territories, spec) {
  const chosen = territories.filter((territory) => matches(territory, spec));
  if (spec.sort === "id") {
    chosen.sort((left, right) => compareIds(left.territoryId, right.territoryId));
    if (spec.order === "desc") {
      chosen.reverse();
    }
  } else {
    chosen.sort((left, right) => compareIds(left.territoryId, right.territoryId));
    chosen.sort((left, right) => {
      const difference = primaryValue(left, spec.sort) - primaryValue(right, spec.sort);
      return spec.order === "desc" ? -difference : difference;
    });
  }
  return spec.limit > 0 ? chosen.slice(0, spec.limit) : chosen;
}

module.exports = { parseFilter, matches, select, compareIds };
