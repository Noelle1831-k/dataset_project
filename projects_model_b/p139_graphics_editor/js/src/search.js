"use strict";
// Predicate search, deterministic comparator sorting, and top-k ranking.
const domain = require("./domain");
const { parseInteger, splitFilter } = require("./lexer");
const { metricValue, renderRow } = require("./metrics");

const INT_FIELDS = {
  w: (image) => image.width,
  h: (image) => image.height,
  bg: (image) => image.bg,
  bright: (image) => image.bright,
  contrast: (image) => image.contrast,
  rev: (image) => image.revision,
  texts: (image) => image.texts,
  textlen: (image) => image.textlen,
  shapes: (image) => image.shapes,
  area: (image) => image.area,
  ink: domain.ink
};
const SORT_FIELDS = ["id", "w", "h", "bg", "rev", "ink"];

function compare(left, right, field, descending) {
  if (field === "id") {
    if (left.id === right.id) return 0;
    const result = left.id < right.id ? -1 : 1;
    return descending ? -result : result;
  }
  const leftValue = INT_FIELDS[field](left);
  const rightValue = INT_FIELDS[field](right);
  if (leftValue !== rightValue) {
    return (leftValue > rightValue ? 1 : -1) * (descending ? -1 : 1);
  }
  if (left.id === right.id) return 0;
  return left.id < right.id ? -1 : 1;
}

function matches(image, terms) {
  for (const term of terms) {
    let result;
    if (term.field === "id") {
      result = image.id === term.value;
    } else if (term.field === "filter") {
      result = image.filterName === term.value;
    } else if (term.field === "state") {
      result = domain.stateName(image) === term.value;
    } else {
      const current = INT_FIELDS[term.field](image);
      if (term.operator === "=") result = current === term.value;
      else if (term.operator === "<") result = current < term.value;
      else if (term.operator === "<=") result = current <= term.value;
      else if (term.operator === ">") result = current > term.value;
      else result = current >= term.value;
    }
    if (!result) return false;
  }
  return true;
}

function parseQuery(tokens) {
  const terms = [];
  let sortField = "id";
  let descending = false;
  let limit = 100;
  for (const token of tokens) {
    const pair = splitFilter(token);
    if (pair === null) return { error: "ERR SYNTAX" };
    const field = pair.field;
    if (field === "sort") {
      const pieces = pair.value.split(":");
      if (pieces.length > 2 || pieces[0] === "" ||
          (pieces.length === 2 && pieces[1] === "")) {
        return { error: "ERR SYNTAX" };
      }
      sortField = pieces[0];
      if (!SORT_FIELDS.includes(sortField)) return { error: "ERR ARG" };
      const direction = pieces.length === 2 ? pieces[1].toLowerCase() : "asc";
      if (direction !== "asc" && direction !== "desc") return { error: "ERR ARG" };
      descending = direction === "desc";
    } else if (field === "limit") {
      limit = parseInteger(pair.value);
      if (limit === null) return { error: "ERR TYPE" };
      if (limit < 1 || limit > 100) return { error: "ERR RANGE" };
    } else if (field === "id") {
      if (pair.operator !== "=") return { error: "ERR ARG" };
      terms.push({ field, operator: pair.operator, value: pair.value });
    } else if (field === "filter") {
      const value = pair.value.toUpperCase();
      if (pair.operator !== "=" || !domain.validFilter(value)) return { error: "ERR ARG" };
      terms.push({ field, operator: pair.operator, value });
    } else if (field === "state") {
      const value = pair.value.toLowerCase();
      if (pair.operator !== "=" || !["active", "removed"].includes(value)) {
        return { error: "ERR ARG" };
      }
      terms.push({ field, operator: pair.operator, value });
    } else if (Object.prototype.hasOwnProperty.call(INT_FIELDS, field)) {
      const value = parseInteger(pair.value);
      if (value === null) return { error: "ERR TYPE" };
      terms.push({ field, operator: pair.operator, value });
    } else {
      return { error: "ERR ARG" };
    }
  }
  if (!terms.some((term) => term.field === "state")) {
    terms.push({ field: "state", operator: "=", value: "active" });
  }
  return { terms, sortField, descending, limit };
}

function findImages(registry, tokens) {
  const query = parseQuery(tokens);
  if (query.error !== undefined) return query.error;
  const matched = registry.allItems().filter((image) => matches(image, query.terms));
  matched.sort((left, right) => compare(left, right, query.sortField, query.descending));
  const shown = matched.slice(0, query.limit);
  const lines = [`FOUND n=${shown.length}`];
  for (const image of shown) lines.push(renderRow(image));
  return lines.join("\n");
}

function rankImages(registry, tokens) {
  if (tokens.length !== 2) return "ERR SYNTAX";
  const field = tokens[0].toLowerCase();
  if (!["w", "h", "rev", "ink"].includes(field)) return "ERR ARG";
  const count = parseInteger(tokens[1]);
  if (count === null) return "ERR TYPE";
  if (count < 1 || count > 50) return "ERR RANGE";
  const images = registry.activeItems();
  images.sort((left, right) => compare(left, right, field, true));
  const lines = [`RANK metric=${field} k=${count}`];
  let position = 1;
  for (const image of images.slice(0, count)) {
    lines.push(`ROW rank=${position} id=${image.id} value=${metricValue(image, field)}`);
    position += 1;
  }
  return lines.join("\n");
}

module.exports = { findImages, rankImages, compare, parseQuery };
