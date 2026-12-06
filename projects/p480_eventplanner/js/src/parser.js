"use strict";

const CATEGORIES = ["caterer", "photographer", "decorator", "entertainment"];
const EVENT_TYPES = ["wedding", "conference", "party"];

function tokenize(line) {
  const stripped = line.trim();
  if (!stripped) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parse_int(tok, low, high) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let body = tok;
  if (tok[0] === "+" || tok[0] === "-") {
    body = tok.slice(1);
  }
  if (!/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = Number(tok);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parse_category(tok) {
  if (tok === undefined || CATEGORIES.indexOf(tok) < 0) {
    return null;
  }
  return tok;
}

function parse_name(tok, limit) {
  const max = limit === undefined ? 24 : limit;
  if (tok === undefined || !/^[A-Za-z0-9_-]{1,24}$/.test(tok)) {
    return null;
  }
  if (tok.length > max) {
    return null;
  }
  return tok;
}

function parse_tags(tok, limit) {
  const max = limit === undefined ? 24 : limit;
  if (tok === undefined || tok.length === 0 || tok.length > max) {
    return null;
  }
  return tok;
}

function parse_requirements(tok) {
  if (tok === undefined || tok === "") {
    return { ok: false, reqs: [] };
  }
  if (tok === "-") {
    return { ok: true, reqs: [] };
  }
  const seen = [];
  const parts = tok.split(",");
  for (let i = 0; i < parts.length; i += 1) {
    const part = parts[i];
    if (CATEGORIES.indexOf(part) < 0 || seen.indexOf(part) >= 0) {
      return { ok: false, reqs: [] };
    }
    seen.push(part);
  }
  seen.sort();
  return { ok: true, reqs: seen };
}

function parse_event_type(tok) {
  if (tok === undefined || EVENT_TYPES.indexOf(tok) < 0) {
    return null;
  }
  return tok;
}

module.exports = {
  CATEGORIES,
  EVENT_TYPES,
  tokenize,
  parse_int,
  parse_category,
  parse_name,
  parse_tags,
  parse_requirements,
  parse_event_type,
};
