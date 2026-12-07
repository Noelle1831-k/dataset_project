"use strict";

// Predicate evaluation, stable multi-key ordering, and top-K ranking.
const { parseIntStrict, checkKeys } = require("./lexer");
const { scoreOf, statusOf } = require("./domain");

const MODES = ["all", "ready", "training", "blocked"];
const SORTS = ["id", "score", "attr", "complexity", "progression"];
const ORDERS = ["asc", "desc"];
const QUERY_KEYS = ["mode", "min_attr", "max_complexity", "min_progression",
  "sort", "order", "limit"];

function fieldValue(skill, field) {
  if (field === "id") return skill.skill;
  if (field === "score") return scoreOf(skill);
  if (field === "attr") return skill.attr;
  if (field === "complexity") return skill.complexity;
  return skill.progression;
}

function compareValues(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function evaluateQuery(registry, values) {
  if (!checkKeys(values, QUERY_KEYS)) return ["ERR ARG"];
  const mode = (values.mode || "all").toLowerCase();
  const sort = (values.sort || "score").toLowerCase();
  const order = (values.order || "desc").toLowerCase();
  if (!MODES.includes(mode) || !SORTS.includes(sort) || !ORDERS.includes(order)) {
    return ["ERR ARG"];
  }
  const minAttr = parseIntStrict(values.min_attr || "0", 0, 100);
  const maxComplexity = parseIntStrict(values.max_complexity || "10", 1, 10);
  const minProgression = parseIntStrict(values.min_progression || "0", 0, 100);
  const limit = parseIntStrict(values.limit || "100", 1, 100);
  if ([minAttr, maxComplexity, minProgression, limit].includes(null)) {
    return ["ERR ARG"];
  }
  const rows = registry.allItems().filter((skill) => {
    if (mode !== "all" && statusOf(skill).toLowerCase() !== mode) return false;
    if (skill.attr < minAttr || skill.complexity > maxComplexity) return false;
    return skill.progression >= minProgression;
  });
  rows.sort((left, right) => compareValues(left.skill, right.skill));
  rows.sort((left, right) => {
    const direction = compareValues(fieldValue(left, sort), fieldValue(right, sort));
    return order === "desc" ? -direction : direction;
  });
  const selected = rows.slice(0, limit);
  const output = [`RESULT count=${selected.length}`];
  for (const skill of selected) {
    output.push(`SKILL ${skill.skill} score=${scoreOf(skill)} ` +
      `status=${statusOf(skill)} attr=${skill.attr} ` +
      `complexity=${skill.complexity} progression=${skill.progression}`);
  }
  return output;
}

function evaluateLeaderboard(registry, values) {
  if (!checkKeys(values, ["top"]) || values.top === undefined) return ["ERR ARG"];
  const top = parseIntStrict(values.top, 1, 100);
  if (top === null) return ["ERR ARG"];
  const items = registry.allItems();
  items.sort((left, right) => compareValues(left.skill, right.skill));
  items.sort((left, right) => scoreOf(right) - scoreOf(left));
  const output = [];
  let position = 1;
  for (const skill of items.slice(0, top)) {
    output.push(`RANK ${position} ${skill.skill} score=${scoreOf(skill)} ` +
      `status=${statusOf(skill)}`);
    position += 1;
  }
  return output;
}

module.exports = { evaluateQuery, evaluateLeaderboard };
