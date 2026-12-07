"use strict";
const { CATEGORIES, scoreFor, siteLine } = require("./domain");
const { parseInteger, validToken } = require("./lexer");
function parseFilter(args) {
  const values = { country: null, category: null, min_rating: 0, max_cost: 1000000,
    sort: "rating", order: "desc", limit: 100 };
  const seen = new Set();
  for (const arg of args) {
    const at = arg.indexOf("=");
    if (at < 1) {
      return null;
    }
    const key = arg.slice(0, at);
    const value = arg.slice(at + 1);
    if (seen.has(key) || !(key in values)) {
      return null;
    }
    seen.add(key);
    if (key === "country" && validToken(value)) {
      values.country = value;
    } else if (key === "category" && CATEGORIES.includes(value)) {
      values.category = value;
    } else if (key === "min_rating") {
      values.min_rating = parseInteger(value, 0, 100);
      if (values.min_rating === null) return null;
    } else if (key === "max_cost") {
      values.max_cost = parseInteger(value, 0, 1000000);
      if (values.max_cost === null) return null;
    } else if (key === "limit") {
      values.limit = parseInteger(value, 1, 100);
      if (values.limit === null) return null;
    } else if (key === "sort" && ["rating", "cost", "id"].includes(value)) {
      values.sort = value;
    } else if (key === "order" && ["asc", "desc"].includes(value)) {
      values.order = value;
    } else {
      return null;
    }
  }
  return values;
}
function compareText(left, right) {
  return left < right ? -1 : left > right ? 1 : 0;
}
function filterSites(sites, options) {
  const matches = sites.filter((site) => {
    if (options.country !== null && site.country !== options.country) return false;
    if (options.category !== null && site.category !== options.category) return false;
    return site.rating >= options.min_rating && site.cost <= options.max_cost;
  });
  matches.sort((left, right) => {
    const descending = options.order === "desc";
    if (options.sort === "rating" && left.rating !== right.rating) {
      return descending ? right.rating - left.rating : left.rating - right.rating;
    }
    if (options.sort === "cost" && left.cost !== right.cost) {
      return descending ? right.cost - left.cost : left.cost - right.cost;
    }
    if (options.sort === "id") {
      const order = compareText(left.sid, right.sid);
      return descending ? -order : order;
    }
    return compareText(left.sid, right.sid);
  });
  return matches.slice(0, options.limit);
}
function renderFilter(sites, options) {
  const selected = filterSites(sites, options);
  return [`RESULT ${selected.length}`].concat(selected.map(siteLine));
}
function leaderboard(sites, count) {
  const ranked = sites.slice().sort((left, right) => {
    const leftScore = scoreFor(left);
    const rightScore = scoreFor(right);
    if (leftScore !== rightScore) return rightScore - leftScore;
    if (left.rating !== right.rating) return right.rating - left.rating;
    return compareText(left.sid, right.sid);
  }).slice(0, count);
  const lines = [`LEADERBOARD ${ranked.length}`];
  ranked.forEach((site, index) => lines.push(`${index + 1} ${site.sid} ${scoreFor(site)}`));
  return lines;
}
module.exports = { parseFilter, filterSites, renderFilter, leaderboard };
