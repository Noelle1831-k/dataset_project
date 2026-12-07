// Line tokenizer and strict integer or argument validation helpers.
"use strict";

const MAX_TITLE = 80;
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parse_int(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const text = String(token).trim();
  if (text === "" || text[0] === "+") {
    return null;
  }
  let body = text;
  let negative = false;
  if (text[0] === "-") {
    negative = true;
    body = text.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = parseInt(body, 10);
  if (value > INT_LIMIT) {
    return null;
  }
  return negative ? -value : value;
}

function in_range(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function normalize_title(tokens) {
  const title = tokens.join(" ");
  if (title.length < 1 || title.length > MAX_TITLE) {
    return null;
  }
  for (let i = 0; i < title.length; i += 1) {
    const code = title.charCodeAt(i);
    if (code < 32 || code > 126) {
      return null;
    }
  }
  return title;
}

function parse_status(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const upper = String(token).toUpperCase();
  if (upper === "TODO" || upper === "DONE" || upper === "ALL") {
    return upper;
  }
  return null;
}

function parse_add(tokens) {
  if (tokens.length < 5) {
    return null;
  }
  const id = parse_int(tokens[0]);
  const priority = parse_int(tokens[1]);
  const duration = parse_int(tokens[2]);
  const deadline = parse_int(tokens[3]);
  if (!in_range(id, 1, 999999)) {
    return null;
  }
  if (!in_range(priority, 1, 5)) {
    return null;
  }
  if (!in_range(duration, 1, 1440)) {
    return null;
  }
  if (!in_range(deadline, 0, 20000)) {
    return null;
  }
  const title = normalize_title(tokens.slice(4));
  if (title === null) {
    return null;
  }
  return { id: id, priority: priority, duration: duration, deadline: deadline, title: title };
}

function parse_update(tokens) {
  if (tokens.length !== 4) {
    return null;
  }
  const id = parse_int(tokens[0]);
  const priority = parse_int(tokens[1]);
  const duration = parse_int(tokens[2]);
  const deadline = parse_int(tokens[3]);
  if (!in_range(id, 1, 999999)) {
    return null;
  }
  if (!in_range(priority, 1, 5) || !in_range(duration, 1, 1440)) {
    return null;
  }
  if (!in_range(deadline, 0, 20000)) {
    return null;
  }
  return { id: id, priority: priority, duration: duration, deadline: deadline };
}

function parse_id(tokens) {
  if (tokens.length !== 1) {
    return null;
  }
  const id = parse_int(tokens[0]);
  if (!in_range(id, 1, 999999)) {
    return null;
  }
  return id;
}

module.exports = {
  tokenize: tokenize,
  parse_int: parse_int,
  in_range: in_range,
  normalize_title: normalize_title,
  parse_status: parse_status,
  parse_add: parse_add,
  parse_update: parse_update,
  parse_id: parse_id,
};
