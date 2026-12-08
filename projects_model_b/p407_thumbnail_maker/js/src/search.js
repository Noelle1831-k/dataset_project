"use strict";

const { STYLES, FILTERS } = require("./domain");
const lexer = require("./lexer");

function compareId(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function filterProjects(registry, tokens) {
  const choices = new Set(["state", "style", "filter", "min_width", "max_width",
    "min_height", "max_height", "min_score", "max_score"]);
  const predicates = {};
  const seen = new Set();
  for (const token of tokens) {
    const pair = lexer.parseKeyValue(token);
    if (pair === null || seen.has(pair.key) || !choices.has(pair.key)) {
      return { ok: false, code: "ARG", lines: [] };
    }
    seen.add(pair.key);
    if (pair.key === "state") {
      if (pair.value !== "DRAFT" && pair.value !== "READY") {
        return { ok: false, code: "ARG", lines: [] };
      }
      predicates.state = pair.value;
    } else if (pair.key === "style" || pair.key === "filter") {
      const allowed = pair.key === "style" ? STYLES : FILTERS;
      if (!allowed.includes(pair.value)) {
        return { ok: false, code: "ARG", lines: [] };
      }
      predicates[pair.key] = pair.value;
    } else {
      const ceiling = pair.key.includes("score") ? 10000 : 4096;
      const number = lexer.parseIntStrict(pair.value);
      if (!lexer.inRange(number, 0, ceiling)) {
        return { ok: false, code: "ARG", lines: [] };
      }
      predicates[pair.key] = number;
    }
  }
  let selected = registry.ordered();
  selected = selected.filter((item) => {
    if (predicates.state !== undefined && item.state !== predicates.state) return false;
    if (predicates.style !== undefined && item.style !== predicates.style) return false;
    if (predicates.filter !== undefined && item.filterName !== predicates.filter) return false;
    if (predicates.min_width !== undefined && item.width < predicates.min_width) return false;
    if (predicates.max_width !== undefined && item.width > predicates.max_width) return false;
    if (predicates.min_height !== undefined && item.height < predicates.min_height) return false;
    if (predicates.max_height !== undefined && item.height > predicates.max_height) return false;
    if (predicates.min_score !== undefined && item.score < predicates.min_score) return false;
    if (predicates.max_score !== undefined && item.score > predicates.max_score) return false;
    return true;
  });
  if (selected.length === 0) {
    return { ok: false, code: "EMPTY", lines: [] };
  }
  selected.sort((left, right) => (right.score - left.score) || compareId(left, right));
  const lines = selected.map((item) => `ITEM id=${item.ident} width=${item.width} `
    + `height=${item.height} style=${item.style} filter=${item.filterName} `
    + `state=${item.state} score=${item.score}`);
  return { ok: true, code: "", lines };
}

function leaderboard(registry, tokens) {
  if (tokens.length === 0 || tokens.length > 2) {
    return { ok: false, code: "SYNTAX", lines: [] };
  }
  const limit = lexer.parseIntStrict(tokens[0]);
  if (!lexer.inRange(limit, 1, 50)) {
    return { ok: false, code: "ARG", lines: [] };
  }
  let sortKey = "score";
  if (tokens.length === 2) {
    const pair = lexer.parseKeyValue(tokens[1]);
    if (pair === null || pair.key !== "sort" || !["score", "area"].includes(pair.value)) {
      return { ok: false, code: "ARG", lines: [] };
    }
    sortKey = pair.value;
  }
  let ready = registry.ordered().filter((item) => item.state === "READY");
  if (ready.length === 0) {
    return { ok: false, code: "EMPTY", lines: [] };
  }
  ready.sort((left, right) => {
    if (sortKey === "score") {
      return (right.score - left.score) || compareId(left, right);
    }
    return (right.width * right.height - left.width * left.height) || compareId(left, right);
  });
  const lines = ready.slice(0, limit).map((item, index) => {
    const area = item.width * item.height;
    return `RANK rank=${index + 1} id=${item.ident} score=${item.score} area=${area}`;
  });
  return { ok: true, code: "", lines };
}

module.exports = { filterProjects, leaderboard };
