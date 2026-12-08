"use strict";

const { LexFailure, parseColor, parseDirection, parseInteger, parsePair } = require("./lexer");
const { strength } = require("./domain");

const FILTER_KEYS = ["minopacity", "maxopacity", "minposition", "maxposition", "direction", "color"];

function parseFilters(tokens) {
  const query = {};
  const seen = new Set();
  for (const token of tokens) {
    const [key, value] = parsePair(token);
    if (!FILTER_KEYS.includes(key)) throw new LexFailure("BAD_KEY");
    if (seen.has(key)) throw new LexFailure("DUP_KEY");
    seen.add(key);
    if (key === "direction") {
      query[key] = parseDirection(value);
    } else if (key === "color") {
      query[key] = parseColor(value);
    } else {
      query[key] = parseInteger(value, 0, 10000);
    }
  }
  if (query.minopacity !== undefined && query.maxopacity !== undefined &&
      query.minopacity > query.maxopacity) throw new LexFailure("RANGE");
  if (query.minposition !== undefined && query.maxposition !== undefined &&
      query.minposition > query.maxposition) throw new LexFailure("RANGE");
  return query;
}

function matches(entity, query) {
  const lowOpacity = query.minopacity === undefined ? 0 : query.minopacity;
  const highOpacity = query.maxopacity === undefined ? 10000 : query.maxopacity;
  const lowPosition = query.minposition === undefined ? 0 : query.minposition;
  const highPosition = query.maxposition === undefined ? 10000 : query.maxposition;
  if (entity.opacity < lowOpacity || entity.opacity > highOpacity) return false;
  if (entity.position < lowPosition || entity.position > highPosition) return false;
  if (query.direction !== undefined && entity.direction !== query.direction) return false;
  if (query.color !== undefined && entity.color !== query.color) return false;
  return true;
}

function comparePosition(left, right) {
  if (left.position !== right.position) return left.position - right.position;
  if (left.opacity !== right.opacity) return right.opacity - left.opacity;
  return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
}

function filterStops(entities, tokens) {
  const query = parseFilters(tokens);
  return entities.filter((entity) => matches(entity, query)).sort(comparePosition);
}

function compareRank(left, right) {
  const leftStrength = strength(left);
  const rightStrength = strength(right);
  if (leftStrength !== rightStrength) return rightStrength - leftStrength;
  if (left.opacity !== right.opacity) return right.opacity - left.opacity;
  return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
}

function leaderboard(entities, amount) {
  return entities.slice().sort(compareRank).slice(0, amount);
}

function renderIds(entities) {
  return entities.length === 0
    ? "-" : entities.map((entity) => entity.ident).join(",");
}

module.exports = { parseFilters, matches, filterStops, leaderboard, renderIds };
