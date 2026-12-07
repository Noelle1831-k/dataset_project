"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function tagArg(value) {
  if (value === "*") {
    return "*";
  }
  if (!parser.validTag(value)) {
    return null;
  }
  return value;
}

function opStats(st, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const tag = tagArg(args[0]);
  if (tag === null) {
    return ["ERR ARG"];
  }
  const items = query.collectTag(st, tag);
  if (items.length === 0) {
    return ["STATS 0 0 0 0 0 0"];
  }
  let total = 0;
  let low = null;
  let high = null;
  const vals = [];
  for (const item of items) {
    total += item.chars;
    vals.push(item.chars);
    if (low === null || item.score < low) {
      low = item.score;
    }
    if (high === null || item.score > high) {
      high = item.score;
    }
  }
  vals.sort(function (x, y) { return x - y; });
  const n = vals.length;
  let median = 0;
  if (n % 2 === 1) {
    median = vals[(n - 1) / 2];
  } else {
    median = Math.floor((vals[n / 2 - 1] + vals[n / 2]) / 2);
  }
  const mean = Math.floor(total / n);
  return ["STATS " + String(n) + " " + String(total) + " " + String(mean) + " " +
    String(median) + " " + String(low) + " " + String(high)];
}

function wrapWords(desc, width) {
  const words = desc.split(/\s+/).filter(function (part) { return part.length > 0; });
  const rows = [];
  let cur = "";
  for (const word of words) {
    if (cur.length === 0) {
      cur = word;
    } else if (cur.length + 1 + word.length <= width) {
      cur = cur + " " + word;
    } else {
      rows.push(cur);
      cur = word;
    }
  }
  if (cur.length > 0) {
    rows.push(cur);
  }
  return rows;
}

function opWrap(st, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  const width = parser.parseIntStrict(args[1]);
  if (!parser.validId(sid) || !parser.inRange(width, 1, 200)) {
    return ["ERR ARG"];
  }
  const item = store.getItem(st, sid);
  if (item === null) {
    return ["ERR NOTFOUND"];
  }
  const rows = wrapWords(item.desc, width);
  const out = ["WRAP " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    out.push("L" + String(i + 1) + " " + rows[i]);
  }
  return out;
}

module.exports = { tagArg, opStats, wrapWords, opWrap };
