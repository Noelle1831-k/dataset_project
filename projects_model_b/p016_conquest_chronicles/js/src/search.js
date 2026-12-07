"use strict";

const { DomainError, TERRAINS, scoreProvince } = require("./domain");
const { boundedInt, splitPair } = require("./lexer");

const FILTER_KEYS = ["owner", "terrain", "min_garrison", "max_garrison",
  "min_resource", "max_resource", "min_tech", "max_tech"];

function decodeFilter(tokens) {
  const spec = {};
  for (const token of tokens) {
    const [key, value] = splitPair(token);
    if (!FILTER_KEYS.includes(key) ||
        Object.prototype.hasOwnProperty.call(spec, key)) {
      throw new DomainError("ARG");
    }
    if (key === "terrain") {
      const terrain = value.toLowerCase();
      if (!TERRAINS.includes(terrain)) {
        throw new DomainError("ARG");
      }
      spec[key] = terrain;
    } else if (key === "owner") {
      spec[key] = boundedInt(value, 0, 2);
    } else {
      spec[key] = boundedInt(value, 0, 1000000);
    }
  }
  return spec;
}

function matches(province, spec) {
  if (spec.owner !== undefined && province.owner !== spec.owner) {
    return false;
  }
  if (spec.terrain !== undefined && province.terrain !== spec.terrain) {
    return false;
  }
  if (spec.min_garrison !== undefined &&
      province.garrison < spec.min_garrison) {
    return false;
  }
  if (spec.max_garrison !== undefined &&
      province.garrison > spec.max_garrison) {
    return false;
  }
  if (spec.min_resource !== undefined &&
      province.resource < spec.min_resource) {
    return false;
  }
  if (spec.max_resource !== undefined &&
      province.resource > spec.max_resource) {
    return false;
  }
  if (spec.min_tech !== undefined && province.tech < spec.min_tech) {
    return false;
  }
  if (spec.max_tech !== undefined && province.tech > spec.max_tech) {
    return false;
  }
  return true;
}

function filterProvinces(registry, spec) {
  return registry.ordered().filter((province) => matches(province, spec));
}

function renderFilter(registry, tokens) {
  const found = filterProvinces(registry, decodeFilter(tokens));
  const lines = [`COUNT ${found.length}`];
  for (const province of found) {
    lines.push(`PROV ${province.pid} ${province.terrain} ` +
      `${province.owner} ${province.garrison} ` +
      `${province.resource} ${province.tech}`);
  }
  return lines;
}

function topProvinces(registry, limit) {
  const ranked = registry.ordered().sort((left, right) => {
    const scoreDelta = scoreProvince(right) - scoreProvince(left);
    if (scoreDelta !== 0) {
      return scoreDelta;
    }
    if (left.garrison !== right.garrison) {
      return right.garrison - left.garrison;
    }
    return left.pid - right.pid;
  });
  return ranked.slice(0, limit);
}

module.exports = { FILTER_KEYS, decodeFilter, matches,
  filterProvinces, renderFilter, topProvinces };
