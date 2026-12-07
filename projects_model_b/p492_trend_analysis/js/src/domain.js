"use strict";

const { parseIntValue, parseEnum } = require("./lexer");

const CATEGORIES = new Set([
  "politics", "sports", "entertainment", "technology", "health", "business",
]);
const TRACK_FIELDS = ["id", "topic", "category", "sentiment", "reach", "engagement"];
const UPDATE_FIELDS = TRACK_FIELDS.slice();
const MAX_ITEMS = 500;

function validWord(text, limit, extra) {
  if (text.length === 0 || text.length > limit) return false;
  for (let index = 0; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || extra.includes(text[index]))) return false;
  }
  return true;
}

function score(entity) {
  const weighted = Math.floor((entity.reach * 7 + entity.engagement * 3) / 10);
  return weighted + (entity.sentiment + 100) * 50;
}

function makeTrend(pairs) {
  for (const field of TRACK_FIELDS) {
    if (!Object.prototype.hasOwnProperty.call(pairs, field)) {
      return { ok: false, code: "ARG" };
    }
  }
  if (!validWord(pairs.id, 16, "_") || !validWord(pairs.topic, 32, "_-")) {
    return { ok: false, code: "ARG" };
  }
  const category = parseEnum(pairs.category, CATEGORIES);
  if (!category.ok) return category;
  const sentiment = parseIntValue(pairs.sentiment, -100, 100);
  if (!sentiment.ok) return sentiment;
  const reach = parseIntValue(pairs.reach, 0, 1000000);
  if (!reach.ok) return reach;
  const engagement = parseIntValue(pairs.engagement, 0, 1000000);
  if (!engagement.ok) return engagement;
  return {
    ok: true,
    entity: {
      id: pairs.id, topic: pairs.topic, category: category.value,
      sentiment: sentiment.value, reach: reach.value, engagement: engagement.value,
    },
  };
}

function changeTrend(entity, pairs) {
  const revised = {
    id: entity.id, topic: entity.topic, category: entity.category,
    sentiment: entity.sentiment, reach: entity.reach, engagement: entity.engagement,
  };
  for (const key of Object.keys(pairs)) {
    if (key === "id") continue;
    if (key === "topic") {
      if (!validWord(pairs[key], 32, "_-")) return { ok: false, code: "ARG" };
      revised.topic = pairs[key];
    } else if (key === "category") {
      const category = parseEnum(pairs[key], CATEGORIES);
      if (!category.ok) return category;
      revised.category = category.value;
    } else {
      const low = key === "sentiment" ? -100 : 0;
      const high = key === "sentiment" ? 100 : 1000000;
      const value = parseIntValue(pairs[key], low, high);
      if (!value.ok) return value;
      revised[key] = value.value;
    }
  }
  return { ok: true, entity: revised };
}

module.exports = {
  CATEGORIES, TRACK_FIELDS, UPDATE_FIELDS, MAX_ITEMS,
  validWord, score, makeTrend, changeTrend,
};
