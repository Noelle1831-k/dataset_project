"use strict";

const { parse_int, kind_name } = require("./parser");

function id_num(cid) {
  if (!cid || cid[0] !== "C") {
    return 0;
  }
  let val = 0;
  for (const ch of cid.slice(1)) {
    if (!(ch >= "0" && ch <= "9")) {
      return 0;
    }
    val = val * 10 + Number(ch);
  }
  return val;
}

function less(a, b) {
  if (a.weight !== b.weight) {
    return a.weight > b.weight;
  }
  return id_num(a.cid) < id_num(b.cid);
}

function sort_cases(cases, kindFilter, minWeight) {
  const picked = [];
  for (const c of cases) {
    if (kindFilter >= 0 && c.kind !== kindFilter) {
      continue;
    }
    if (c.weight < minWeight) {
      continue;
    }
    picked.push(c);
  }
  for (let i = 1; i < picked.length; i += 1) {
    const key = picked[i];
    let j = i - 1;
    while (j >= 0 && less(key, picked[j])) {
      picked[j + 1] = picked[j];
      j -= 1;
    }
    picked[j + 1] = key;
  }
  return picked;
}

function format_case(c) {
  const parts = c.args.map((v) => String(v)).join(" ");
  return "CASE " + c.cid + " " + kind_name(c.kind) + " " + String(c.weight) + " " + parts + " => " + String(c.expected);
}

function op_top(store, tok) {
  if (tok.length !== 3) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const k = parse_int(tok[2]);
  if (k === null || k < 1 || k > 10000) {
    return "ERR ARG";
  }
  const rows = sort_cases(suite.cases, -1, 0);
  let shown = 0;
  const lines = [];
  for (const c of rows) {
    if (shown >= k) {
      break;
    }
    shown += 1;
    lines.push("RANK " + String(shown) + " " + c.cid + " " + kind_name(c.kind) + " " + String(c.weight));
  }
  lines.push("END TOP " + String(shown));
  return lines.join("\n");
}

module.exports = { id_num, less, sort_cases, format_case, op_top };
