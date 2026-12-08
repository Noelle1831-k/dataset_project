"use strict";

// Predicate filtering, multi-key ordering, and top-K leaderboard selection.

const { CATEGORIES, SORTS, STATUSES, progressOf, scoreOf } = require("./domain");
const { LexError, decodeNonNegative, validToken } = require("./lexer");

const FILTER_KEYS = new Set([
  "category", "status", "tag", "min_progress", "max_progress",
  "min_difficulty", "max_difficulty", "sort", "order", "limit",
]);
const LEADERBOARD_KEYS = new Set(["metric", "top"]);

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function parseFilters(fields) {
  for (const key of Object.keys(fields)) {
    if (!FILTER_KEYS.has(key)) {
      throw new LexError("ARG");
    }
  }
  let category = hasField(fields, "category") ? fields.category.toUpperCase() : null;
  if (category !== null && !CATEGORIES.includes(category)) {
    throw new LexError("ENUM");
  }
  let status = hasField(fields, "status") ? fields.status.toUpperCase() : null;
  if (status !== null && !STATUSES.includes(status)) {
    throw new LexError("ENUM");
  }
  let tag = hasField(fields, "tag") ? fields.tag.toLowerCase() : null;
  if (tag !== null && !validToken(tag, 12)) {
    throw new LexError("TAG");
  }
  const lowProgress = hasField(fields, "min_progress") ? decodeNonNegative(fields.min_progress) : 0;
  const highProgress = hasField(fields, "max_progress") ? decodeNonNegative(fields.max_progress) : 10000;
  const lowDifficulty = hasField(fields, "min_difficulty") ? decodeNonNegative(fields.min_difficulty) : 1;
  const highDifficulty = hasField(fields, "max_difficulty") ? decodeNonNegative(fields.max_difficulty) : 5;
  if (lowProgress > highProgress || lowProgress < 0 || highProgress > 10000) {
    throw new LexError("RANGE");
  }
  if (lowDifficulty > highDifficulty || lowDifficulty < 1 || highDifficulty > 5) {
    throw new LexError("RANGE");
  }
  const sort = hasField(fields, "sort") ? fields.sort.toLowerCase() : "id";
  if (!SORTS.includes(sort)) {
    throw new LexError("ENUM");
  }
  const order = hasField(fields, "order") ? fields.order.toLowerCase() : "asc";
  if (order !== "asc" && order !== "desc") {
    throw new LexError("ENUM");
  }
  const limit = hasField(fields, "limit") ? decodeNonNegative(fields.limit) : 100;
  if (limit < 1 || limit > 100) {
    throw new LexError("RANGE");
  }
  return {
    category, status, tag, lowProgress, highProgress,
    lowDifficulty, highDifficulty, sort, order, limit,
  };
}

function matches(quest, criteria) {
  if (criteria.category !== null && quest.category !== criteria.category) {
    return false;
  }
  if (criteria.status !== null && quest.status !== criteria.status) {
    return false;
  }
  if (criteria.tag !== null && !quest.tags.includes(criteria.tag)) {
    return false;
  }
  const progress = progressOf(quest);
  if (progress < criteria.lowProgress || progress > criteria.highProgress) {
    return false;
  }
  if (quest.difficulty < criteria.lowDifficulty || quest.difficulty > criteria.highDifficulty) {
    return false;
  }
  return true;
}

function primaryValue(quest, sortKey) {
  if (sortKey === "progress") {
    return progressOf(quest);
  }
  if (sortKey === "score") {
    return scoreOf(quest);
  }
  return quest.difficulty;
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortQuests(quests, sortKey, order) {
  return quests.slice().sort((left, right) => {
    if (sortKey === "id") {
      const ids = compareIds(left, right);
      return order === "desc" ? -ids : ids;
    }
    const diff = primaryValue(left, sortKey) - primaryValue(right, sortKey);
    if (diff !== 0) {
      return order === "desc" ? -diff : diff;
    }
    return compareIds(left, right);
  });
}

function filterQuests(quests, fields) {
  const criteria = parseFilters(fields);
  const selected = quests.filter((quest) => matches(quest, criteria));
  const ordered = sortQuests(selected, criteria.sort, criteria.order);
  return ordered.slice(0, criteria.limit);
}

function leaderboard(quests, fields) {
  for (const key of Object.keys(fields)) {
    if (!LEADERBOARD_KEYS.has(key)) {
      throw new LexError("ARG");
    }
  }
  if (!hasField(fields, "metric")) {
    throw new LexError("ARG");
  }
  const metric = fields.metric.toLowerCase();
  if (!["progress", "score", "difficulty"].includes(metric)) {
    throw new LexError("ENUM");
  }
  const top = hasField(fields, "top") ? decodeNonNegative(fields.top) : 5;
  if (top < 1 || top > 20) {
    throw new LexError("RANGE");
  }
  const ranked = quests.slice().sort((left, right) => {
    const leftValue = metricValue(left, metric);
    const rightValue = metricValue(right, metric);
    if (leftValue !== rightValue) {
      return rightValue - leftValue;
    }
    if (progressOf(left) !== progressOf(right)) {
      return progressOf(right) - progressOf(left);
    }
    return compareIds(left, right);
  });
  return { rows: ranked.slice(0, top), metric };
}

function metricValue(quest, metric) {
  if (metric === "progress") {
    return progressOf(quest);
  }
  if (metric === "score") {
    return scoreOf(quest);
  }
  return quest.difficulty;
}

module.exports = { parseFilters, matches, sortQuests, filterQuests, leaderboard, metricValue, compareIds };
