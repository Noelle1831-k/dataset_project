"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function opAdd(st, hist, args) {
  if (args.length < 6) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  const tag = args[1];
  const lang = args[2];
  const chars = parser.parseIntStrict(args[3]);
  const score = parser.parseIntStrict(args[4]);
  const desc = args.slice(5).join(" ");
  if (!parser.validId(sid) || !parser.validTag(tag) || !parser.validLang(lang)) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(chars, 0, 1000000) || !parser.inRange(score, 0, 10000)) {
    return ["ERR ARG"];
  }
  if (!parser.validText(desc, store.MAX_DESC_LEN)) {
    return ["ERR ARG"];
  }
  if (store.getItem(st, sid) !== null) {
    return ["ERR DUP"];
  }
  if (store.isFull(st)) {
    return ["ERR FULL"];
  }
  history.record(hist, "ADD", sid, null);
  store.putItem(st, store.makeItem(sid, tag, lang, chars, score, desc));
  return ["OK ADD " + sid + " " + String(store.snippetCount(st))];
}

function opUpd(st, hist, args) {
  if (args.length < 4) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  const chars = parser.parseIntStrict(args[1]);
  const score = parser.parseIntStrict(args[2]);
  const desc = args.slice(3).join(" ");
  if (!parser.validId(sid)) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(chars, 0, 1000000) || !parser.inRange(score, 0, 10000)) {
    return ["ERR ARG"];
  }
  if (!parser.validText(desc, store.MAX_DESC_LEN)) {
    return ["ERR ARG"];
  }
  const item = store.getItem(st, sid);
  if (item === null) {
    return ["ERR NOTFOUND"];
  }
  history.record(hist, "UPD", sid, item);
  item.chars = chars;
  item.score = score;
  item.desc = desc;
  return ["OK UPD " + sid + " " + String(score)];
}

function opRetag(st, hist, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  const tag = args[1];
  if (!parser.validId(sid) || !parser.validTag(tag)) {
    return ["ERR ARG"];
  }
  const item = store.getItem(st, sid);
  if (item === null) {
    return ["ERR NOTFOUND"];
  }
  history.record(hist, "RETAG", sid, item);
  item.tag = tag;
  return ["OK RETAG " + sid + " " + tag];
}

function opDel(st, hist, args) {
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
  history.record(hist, "DEL", sid, item);
  store.dropItem(st, sid);
  return ["OK DEL " + sid + " " + String(store.snippetCount(st))];
}

module.exports = { opAdd, opUpd, opRetag, opDel };
