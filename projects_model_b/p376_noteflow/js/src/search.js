/* Predicate filtering, stable sorting, and top-K rendering. */
"use strict";

const { COLORS, SORT_FIELDS, MAX_WORDS, FlowError } = require("./domain");
const { parseInteger, parseText, splitPair } = require("./lexer");
const { noteRow, scoreFor, summarize } = require("./metrics");

const FILTER_KEYS = ["color", "priority", "min_words", "max_words", "linked",
  "title", "sort", "dir", "limit"];

function parseFilter(args) {
  const options = {};
  for (const token of args) {
    const [key, value] = splitPair(token);
    if (!FILTER_KEYS.includes(key) || Object.prototype.hasOwnProperty.call(options, key)) {
      throw new FlowError("BAD_FIELD");
    }
    options[key] = value;
  }
  if ("color" in options && !COLORS.includes(options.color)) {
    throw new FlowError("BAD_VALUE");
  }
  if ("priority" in options) parseInteger(options.priority, 1, 5);
  const minimum = "min_words" in options
    ? parseInteger(options.min_words, 0, MAX_WORDS) : 0;
  const maximum = "max_words" in options
    ? parseInteger(options.max_words, 0, MAX_WORDS) : MAX_WORDS;
  if (minimum > maximum) throw new FlowError("ARG");
  if ("linked" in options) parseInteger(options.linked, 0, 1);
  if ("title" in options) parseText(options.title);
  if ("sort" in options && !SORT_FIELDS.includes(options.sort)) {
    throw new FlowError("BAD_VALUE");
  }
  if ("dir" in options && options.dir !== "asc" && options.dir !== "desc") {
    throw new FlowError("BAD_VALUE");
  }
  if ("limit" in options) parseInteger(options.limit, 1, 100);
  return options;
}

function matches(registry, note, options) {
  if ("color" in options && note.color !== options.color) return false;
  if ("priority" in options && note.priority !== Number(options.priority)) return false;
  if ("min_words" in options && note.words < Number(options.min_words)) return false;
  if ("max_words" in options && note.words > Number(options.max_words)) return false;
  if ("title" in options && note.title !== options.title) return false;
  if ("linked" in options) {
    const linked = registry.linked(note.ident);
    if ((options.linked === "1") !== linked) return false;
  }
  return true;
}

function primaryValue(row, field) {
  const [note, score, outgoing, incoming] = row;
  if (field === "id") return note.ident;
  if (field === "title") return note.title;
  if (field === "words") return note.words;
  if (field === "priority") return note.priority;
  if (field === "score") return score;
  if (field === "out") return outgoing;
  return incoming;
}

function comparePrimary(left, right, descending) {
  if (left === right) return 0;
  const forward = left < right ? -1 : 1;
  return descending ? -forward : forward;
}

function filterNotes(registry, args) {
  const options = parseFilter(args);
  const rows = [];
  for (const note of registry.activeNotes()) {
    if (matches(registry, note, options)) {
      const [score, outgoing, incoming] = scoreFor(registry, note);
      rows.push([note, score, outgoing, incoming]);
    }
  }
  const field = "sort" in options ? options.sort : "score";
  const descending = ("dir" in options ? options.dir : "desc") === "desc";
  rows.sort((left, right) => {
    const a = left[0].ident;
    const b = right[0].ident;
    return a < b ? -1 : a > b ? 1 : 0;
  });
  rows.sort((left, right) => comparePrimary(
    primaryValue(left, field), primaryValue(right, field), descending));
  const scale = summarize(rows.map((row) => row[0]));
  const lines = ["RESULT count=" + scale[0] + " avg_words=" + scale[1] +
    " median_words=" + scale[2] + " p90_words=" + scale[3]];
  const maximum = "limit" in options ? Number(options.limit) : 100;
  for (const row of rows.slice(0, maximum)) lines.push(noteRow(registry, row[0]));
  return lines;
}

module.exports = { parseFilter, matches, filterNotes };
