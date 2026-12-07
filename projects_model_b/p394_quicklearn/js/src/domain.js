"use strict";

const { ProtocolError, hasField, parseInteger, parseName } = require("./lexer");

const FORMAT_BONUS = Object.freeze({ summary: 250, guide: 100, flashcards: 150 });
const MUTABLE = ["title", "category", "level", "minutes", "rating", "format"];

function parseFormat(fields, required) {
  if (!hasField(fields, "format")) {
    if (required) throw new ProtocolError("ARG");
    return undefined;
  }
  const value = fields.format;
  if (!hasField(FORMAT_BONUS, value)) throw new ProtocolError("ARG");
  return value;
}

function createEntry(fields) {
  return Object.freeze({
    id: parseName(fields, "id", 24, true),
    title: parseName(fields, "title", 40, true),
    category: parseName(fields, "category", 20, true),
    level: parseInteger(fields, "level", 1, 5, 0, true),
    minutes: parseInteger(fields, "minutes", 1, 600, 0, true),
    rating: parseInteger(fields, "rating", 0, 10000, 0, true),
    format: parseFormat(fields, true),
  });
}

function mergeEntry(entry, fields) {
  if (!MUTABLE.some((key) => hasField(fields, key))) throw new ProtocolError("ARG");
  const title = hasField(fields, "title") ? parseName(fields, "title", 40) : entry.title;
  const category = hasField(fields, "category")
    ? parseName(fields, "category", 20) : entry.category;
  const level = parseInteger(fields, "level", 1, 5, entry.level);
  const minutes = parseInteger(fields, "minutes", 1, 600, entry.minutes);
  const rating = parseInteger(fields, "rating", 0, 10000, entry.rating);
  const format = hasField(fields, "format") ? parseFormat(fields) : entry.format;
  return Object.freeze({ id: entry.id, title, category, level, minutes, rating, format });
}

function quickScore(entry) {
  const raw = entry.rating * 3 + entry.level * 1000
    + (600 - entry.minutes) * 10 + FORMAT_BONUS[entry.format];
  return Math.floor(raw / 2);
}

function compareEntries(left, right) {
  const leftScore = quickScore(left);
  const rightScore = quickScore(right);
  if (leftScore !== rightScore) return rightScore - leftScore;
  if (left.rating !== right.rating) return right.rating - left.rating;
  if (left.minutes !== right.minutes) return left.minutes - right.minutes;
  if (left.level !== right.level) return right.level - left.level;
  if (left.id < right.id) return -1;
  return left.id > right.id ? 1 : 0;
}

function renderItem(entry) {
  return `ITEM id=${entry.id} score=${quickScore(entry)} title=${entry.title}`
    + ` category=${entry.category} level=${entry.level} minutes=${entry.minutes}`
    + ` rating=${entry.rating} format=${entry.format}`;
}

module.exports = {
  FORMAT_BONUS, MUTABLE, parseFormat, createEntry, mergeEntry,
  quickScore, compareEntries, renderItem,
};
