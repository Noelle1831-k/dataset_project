"use strict";

const { kind_name } = require("./parser");
const { sort_cases } = require("./ranking");

function median_weight(cases) {
  if (cases.length === 0) {
    return 0;
  }
  const weights = cases.map((c) => c.weight);
  weights.sort((a, b) => a - b);
  const n = weights.length;
  if (n % 2 === 1) {
    return weights[Math.floor(n / 2)];
  }
  return Math.floor((weights[n / 2 - 1] + weights[n / 2]) / 2);
}

function op_stats(store, tok) {
  if (tok.length !== 2) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const counts = [0, 0, 0, 0];
  let sumw = 0;
  for (const c of suite.cases) {
    counts[c.kind] += 1;
    sumw += c.weight;
  }
  const n = suite.cases.length;
  const mean = n > 0 ? Math.floor(sumw / n) : 0;
  let present = 0;
  for (const v of counts) {
    if (v > 0) {
      present += 1;
    }
  }
  let out = "STATS " + suite.name + " " + String(n) + " " + String(sumw) + " " + String(mean);
  out += " " + String(median_weight(suite.cases)) + " " + String(counts[0]) + " " + String(counts[1]);
  out += " " + String(counts[2]) + " " + String(counts[3]) + " " + String(present * 2500);
  return out;
}

function csv_line(c) {
  const parts = c.args.map((v) => String(v)).join(" ");
  return c.cid + "," + kind_name(c.kind) + "," + String(c.weight) + "," + parts + "," + String(c.expected);
}

function json_line(c) {
  const nums = c.args.map((v) => String(v)).join(",");
  return '{"id":"' + c.cid + '","kind":"' + kind_name(c.kind) + '","weight":' + String(c.weight) + ',"args":[' + nums + '],"expected":' + String(c.expected) + "}";
}

function op_export(store, tok) {
  if (tok.length !== 3) {
    return "ERR ARG";
  }
  const suite = store.find(tok[0]);
  if (suite === null) {
    return "ERR SUITE";
  }
  const mode = tok[2];
  if (mode !== "CSV" && mode !== "JSON") {
    return "ERR MODE";
  }
  const rows = sort_cases(suite.cases, -1, 0);
  const lines = ["BEGIN " + mode + " " + suite.name];
  for (const c of rows) {
    if (mode === "CSV") {
      lines.push(csv_line(c));
    } else {
      lines.push(json_line(c));
    }
  }
  lines.push("END " + mode + " " + String(rows.length));
  return lines.join("\n");
}

module.exports = { median_weight, op_stats, csv_line, json_line, op_export };
