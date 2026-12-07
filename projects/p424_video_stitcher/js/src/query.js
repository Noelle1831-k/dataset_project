"use strict";

const parser = require("./parser");

function matchClip(clip, kind, arg) {
  if (kind === "tier") {
    return clip.tier === arg;
  }
  if (kind === "mindur") {
    return clip.dur >= arg;
  }
  if (kind === "maxdur") {
    return clip.dur <= arg;
  }
  if (kind === "trans") {
    return clip.trans === arg;
  }
  if (kind === "src") {
    return clip.src === arg;
  }
  return false;
}

function parseFilter(kind, raw) {
  if (kind === "tier") {
    return parser.parseTier(raw);
  }
  if (kind === "trans") {
    return parser.parseTrans(raw);
  }
  if (kind === "mindur" || kind === "maxdur") {
    return parser.parseUint(raw, 0, 600000);
  }
  if (kind === "src") {
    return parser.isIdent(raw) ? raw : null;
  }
  return null;
}

function scan(store, kind, arg) {
  const hits = [];
  const clips = store.ordered();
  for (let i = 0; i < clips.length; i += 1) {
    if (matchClip(clips[i], kind, arg)) {
      hits.push(clips[i]);
    }
  }
  return hits;
}

function summarize(hits) {
  let total = 0;
  for (let i = 0; i < hits.length; i += 1) {
    total += hits[i].dur;
  }
  const first = hits.length > 0 ? hits[0].id : "-";
  return { count: hits.length, total: total, first: first };
}

function cmdQuery(store, args) {
  if (args.length !== 2) {
    return parser.err("ARGS");
  }
  const kind = args[0];
  const valid = kind === "tier" || kind === "mindur" || kind === "maxdur" || kind === "trans" || kind === "src";
  if (!valid) {
    return parser.err("DOMAIN");
  }
  const arg = parseFilter(kind, args[1]);
  if (arg === null) {
    return parser.err("NUM");
  }
  const hits = scan(store, kind, arg);
  const summary = summarize(hits);
  return "OK " + summary.count + " " + summary.total + " " + summary.first;
}

function sliceList(store, start, count) {
  const clips = store.ordered();
  if (start > clips.length) {
    return null;
  }
  let end = clips.length;
  if (count >= 0) {
    end = start + count;
    if (end > clips.length) {
      end = clips.length;
    }
  }
  return clips.slice(start, end);
}

function cmdList(store, start, count) {
  const part = sliceList(store, start, count);
  if (part === null) {
    return parser.err("DOMAIN");
  }
  if (part.length === 0) {
    return "OK 0 -";
  }
  const tokens = [];
  for (let i = 0; i < part.length; i += 1) {
    tokens.push(part[i].id + ":" + part[i].dur);
  }
  return "OK " + part.length + " " + tokens.join(" ");
}

module.exports = { matchClip, parseFilter, scan, summarize, cmdQuery, sliceList, cmdList };
