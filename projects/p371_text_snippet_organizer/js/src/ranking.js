"use strict";

const parser = require("./parser");
const store = require("./store");

function ranksBefore(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  if (left.chars !== right.chars) {
    return left.chars < right.chars;
  }
  return left.id < right.id;
}

function sortItems(items) {
  const arr = items.slice();
  for (let i = 1; i < arr.length; i += 1) {
    const cur = arr[i];
    let j = i - 1;
    while (j >= 0 && ranksBefore(cur, arr[j])) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
  }
  return arr;
}

function opTop(st, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const k = parser.parseIntStrict(args[0]);
  const tag = args[1];
  if (!parser.inRange(k, 0, 100)) {
    return ["ERR ARG"];
  }
  if (tag !== "*" && !parser.validTag(tag)) {
    return ["ERR ARG"];
  }
  const pool = store.listItems(st, tag);
  const ordered = sortItems(pool);
  let take = k;
  if (take > ordered.length) {
    take = ordered.length;
  }
  const rows = ["TOPK " + String(take)];
  for (let i = 0; i < take; i += 1) {
    const item = ordered[i];
    rows.push("R" + String(i + 1) + " " + item.id + " " + String(item.score) + " " + String(item.chars));
  }
  return rows;
}

module.exports = { ranksBefore, sortItems, opTop };
