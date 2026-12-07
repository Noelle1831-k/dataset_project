"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function opGet(st, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  if (!parser.validId(sid)) {
    return ["ERR ARG"];
  }
  const item = store.getItem(st, sid);
  if (item === null) {
    return ["ERR NOTFOUND"];
  }
  const line = "GET " + item.id + " " + item.tag + " " + item.lang + " " +
    String(item.chars) + " " + String(item.score) + " " + item.desc;
  return [line];
}

function collectTag(st, tag) {
  if (tag === "*") {
    return store.listItems(st, "*");
  }
  if (!parser.validTag(tag)) {
    return null;
  }
  return store.listItems(st, tag);
}

function opSearch(st, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  const text = args.join(" ");
  if (!parser.validText(text, store.MAX_DESC_LEN)) {
    return ["ERR ARG"];
  }
  const hits = [];
  for (const sid of st.order) {
    const item = st.items[sid];
    if (item.desc.indexOf(text) !== -1) {
      hits.push(item);
    }
  }
  const ordered = ranking.sortItems(hits);
  const rows = ["SEARCH " + String(ordered.length)];
  for (let i = 0; i < ordered.length; i += 1) {
    const item = ordered[i];
    rows.push("S" + String(i + 1) + " " + item.id + " " + String(item.score) + " " + String(item.chars));
  }
  return rows;
}

module.exports = { opGet, collectTag, opSearch };
