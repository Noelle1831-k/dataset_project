"use strict";

const parser = require("./parser");
const store = require("./store");

const FNV_OFFSET = 2166136261;
const FNV_PRIME = 16777619;

function fnv1a(text) {
  let digest = FNV_OFFSET;
  for (let idx = 0; idx < text.length; idx += 1) {
    digest ^= text.charCodeAt(idx);
    digest = Math.imul(digest, FNV_PRIME) >>> 0;
  }
  return digest >>> 0;
}

function cellText(col, raw, fmt) {
  if (raw === "NULL") {
    return fmt === "json" ? "null" : "";
  }
  if (col.type === "bool") {
    if (fmt === "json" || fmt === "xml") {
      return raw === "1" ? "true" : "false";
    }
    return raw;
  }
  if (fmt === "json" && col.type === "str") {
    return '"' + raw + '"';
  }
  return raw;
}

function selectCols(ds, spec) {
  if (spec === "*") {
    const all = [];
    for (let idx = 0; idx < ds.cols.length; idx += 1) {
      all.push(idx);
    }
    return all;
  }
  const indices = [];
  for (const part of spec.split(",")) {
    const idx = store.findCol(ds, part);
    if (idx < 0 || indices.indexOf(idx) >= 0) {
      return null;
    }
    indices.push(idx);
  }
  return indices;
}

function render(ds, fmt, indices) {
  const cols = ds.cols;
  if (fmt === "csv" || fmt === "tsv") {
    const sep = fmt === "csv" ? "," : "\t";
    const rowsep = fmt === "csv" ? ";" : "\n";
    const parts = [indices.map((i) => cols[i].name).join(sep)];
    for (const row of ds.rows) {
      parts.push(indices.map((i) => cellText(cols[i], row.cells[i], fmt)).join(sep));
    }
    return parts.join(rowsep);
  }
  if (fmt === "json") {
    const head = indices.map((i) => '"' + cols[i].name + '"').join(",");
    const body = [];
    for (const row of ds.rows) {
      const cells = indices.map((i) => cellText(cols[i], row.cells[i], fmt)).join(",");
      body.push("[" + cells + "]");
    }
    return '{"columns":[' + head + '],"rows":[' + body.join(",") + "]}";
  }
  const head = indices.map((i) => cols[i].name).join(",");
  const body = [];
  for (const row of ds.rows) {
    let inner = "";
    for (const i of indices) {
      const name = cols[i].name;
      const value = cellText(cols[i], row.cells[i], fmt);
      inner += "<" + name + ">" + value + "</" + name + ">";
    }
    body.push("<row>" + inner + "</row>");
  }
  return '<data cols="' + head + '">' + body.join("") + "</data>";
}

function cmdConv(state, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const name = args[0];
  const fmt = args[1];
  const spec = args[2];
  if (!parser.validName(name)) {
    return "ERR BAD_NAME";
  }
  const ds = store.findDs(state, name);
  if (ds === null) {
    return "ERR NO_DS";
  }
  if (!parser.validFormat(fmt)) {
    return "ERR BAD_FORMAT";
  }
  const indices = selectCols(ds, spec);
  if (indices === null) {
    return "ERR BAD_ARG";
  }
  const payload = render(ds, fmt, indices);
  return "OK CONV " + name + " " + fmt + " " + indices.length + " " + ds.rows.length +
    " " + payload.length + " " + fnv1a(payload);
}

module.exports = { fnv1a, cellText, selectCols, render, cmdConv };
