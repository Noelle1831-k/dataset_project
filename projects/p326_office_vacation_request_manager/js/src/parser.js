"use strict";

const KINDS = ["ANNUAL", "SICK", "UNPAID"];
const STATUSES = ["PENDING", "APPROVED", "REJECTED"];
const INT_RE = /^[+-]?[0-9]+$/;
const EMP_RE = /^[A-Za-z0-9_-]{1,24}$/;

function tokenize(line) {
  return line.split(/\s+/).filter((tok) => tok.length > 0);
}

function parse_int(tok, lo, hi) {
  if (typeof tok !== "string" || !INT_RE.test(tok)) {
    return null;
  }
  const value = Number(tok);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function valid_emp(tok) {
  if (typeof tok !== "string") {
    return false;
  }
  return EMP_RE.test(tok);
}

function parse_kind(tok) {
  for (let i = 0; i < KINDS.length; i += 1) {
    if (KINDS[i] === tok) {
      return KINDS[i];
    }
  }
  return null;
}

function parse_status(tok) {
  for (let i = 0; i < STATUSES.length; i += 1) {
    if (STATUSES[i] === tok) {
      return STATUSES[i];
    }
  }
  return null;
}

function parse_filter(tok, allowed) {
  if (tok === undefined) {
    return null;
  }
  if (tok === "ALL" || tok === "ANY" || tok === "*") {
    return null;
  }
  for (let i = 0; i < allowed.length; i += 1) {
    if (allowed[i] === tok) {
      return allowed[i];
    }
  }
  return false;
}

function canonical_kind(tok) {
  return parse_kind(tok) !== null;
}

module.exports = {
  KINDS,
  STATUSES,
  tokenize,
  parse_int,
  valid_emp,
  parse_kind,
  parse_status,
  parse_filter,
  canonical_kind
};
