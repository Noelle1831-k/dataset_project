"use strict";

const { parse_kind, parse_int } = require("./parser");
const { sort_cases, format_case } = require("./ranking");

function op_list(store, tok) {
  if (tok.length < 2 || tok.length > 3) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  let kind = -1;
  if (tok.length === 3) {
    kind = parse_kind(tok[2]);
    if (kind < 0) {
      return "ERR KIND";
    }
  }
  const rows = sort_cases(suite.cases, kind, 0);
  const lines = [];
  for (const c of rows) {
    lines.push(format_case(c));
  }
  lines.push("END LIST " + String(rows.length));
  return lines.join("\n");
}

function op_find(store, tok) {
  if (tok.length !== 4) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const kind = parse_kind(tok[2]);
  if (kind < 0) {
    return "ERR KIND";
  }
  const minwt = parse_int(tok[3]);
  if (minwt === null || minwt < 0 || minwt > 10000) {
    return "ERR WEIGHT";
  }
  const rows = sort_cases(suite.cases, kind, minwt);
  const lines = [];
  for (const c of rows) {
    lines.push(format_case(c));
  }
  lines.push("END FIND " + String(rows.length));
  return lines.join("\n");
}

module.exports = { op_list, op_find };
