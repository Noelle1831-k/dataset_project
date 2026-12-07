"use strict";

const { ProtocolError, parseWord, parseInteger, parseEnum, parseOption } = require("./lexer");
const { PRICE_MAX, RATING_MAX } = require("./domain");

const SEARCH_KEYS = ["category", "min_price", "max_price", "min_rating", "sort", "limit"];
const LEADER_KEYS = ["category", "k"];

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function parseSearch(args) {
  const query = {
    category: null, minPrice: 0, maxPrice: PRICE_MAX,
    minRating: 0, sort: "id", limit: 100,
  };
  const seen = new Set();
  for (const raw of args) {
    const { key, value } = parseOption(raw, SEARCH_KEYS);
    if (seen.has(key)) throw new ProtocolError("SYNTAX", "duplicate option");
    seen.add(key);
    if (key === "category") query.category = parseWord(value, 24);
    else if (key === "min_price") query.minPrice = parseInteger(value, 0, PRICE_MAX);
    else if (key === "max_price") query.maxPrice = parseInteger(value, 0, PRICE_MAX);
    else if (key === "min_rating") query.minRating = parseInteger(value, 0, RATING_MAX);
    else if (key === "sort") query.sort = parseEnum(value, ["price", "rating", "name", "id"]);
    else query.limit = parseInteger(value, 1, 100);
  }
  if (query.minPrice > query.maxPrice) {
    throw new ProtocolError("ARG", "inverted price range");
  }
  return query;
}

function matches(item, query) {
  return (query.category === null || item.category === query.category)
    && item.price >= query.minPrice && item.price <= query.maxPrice
    && item.rating >= query.minRating;
}

function compareBy(sort) {
  if (sort === "price") {
    return (a, b) => a.price - b.price || b.rating - a.rating
      || compareText(a.name, b.name) || compareText(a.pid, b.pid);
  }
  if (sort === "rating") {
    return (a, b) => b.rating - a.rating || a.price - b.price
      || compareText(a.name, b.name) || compareText(a.pid, b.pid);
  }
  if (sort === "name") {
    return (a, b) => compareText(a.name, b.name) || compareText(a.pid, b.pid);
  }
  return (a, b) => compareText(a.pid, b.pid);
}

function renderItem(item, numbered = false, rank = 0) {
  if (numbered) {
    return `RANK=${rank} id=${item.pid} rating=${item.rating} price=${item.price}`;
  }
  return `ITEM id=${item.pid} name=${item.name} category=${item.category}`
    + ` price=${item.price} stock=${item.stock} rating=${item.rating}`;
}

function runSearch(registry, args) {
  const query = parseSearch(args);
  const hits = registry.all().filter((item) => matches(item, query));
  hits.sort(compareBy(query.sort));
  const limited = hits.slice(0, query.limit);
  return [`COUNT ${limited.length}`, ...limited.map((item) => renderItem(item))];
}

function runLeaderboard(registry, args) {
  let category = null;
  let k = 5;
  const seen = new Set();
  for (const raw of args) {
    const { key, value } = parseOption(raw, LEADER_KEYS);
    if (seen.has(key)) throw new ProtocolError("SYNTAX", "duplicate option");
    seen.add(key);
    if (key === "category") category = parseWord(value, 24);
    else k = parseInteger(value, 1, 100);
  }
  const hits = registry.all().filter((item) => category === null || item.category === category);
  hits.sort((a, b) => b.rating - a.rating || a.price - b.price
    || compareText(a.name, b.name) || compareText(a.pid, b.pid));
  const limited = hits.slice(0, k);
  return [`LEADERBOARD ${limited.length}`,
    ...limited.map((item, index) => renderItem(item, true, index + 1))];
}

module.exports = { parseSearch, compareBy, renderItem, runSearch, runLeaderboard };
