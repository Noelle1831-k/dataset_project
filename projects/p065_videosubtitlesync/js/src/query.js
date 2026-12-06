"use strict";

const { parseBoundedInt, parseIdent, arity } = require("./parser");
const { effectiveStart, effectiveEnd } = require("./store");

const TIME_MAX = 1000000000;

class CueView {
  constructor(index, start, end, text) {
    this.index = index;
    this.start = start;
    this.end = end;
    this.text = text;
  }
}

function buildViews(track) {
  const views = [];
  let index = 0;
  for (const cue of track.cues) {
    const es = effectiveStart(track, cue);
    const ee = effectiveEnd(track, cue);
    views.push(new CueView(index, es, ee, cue.text));
    index += 1;
  }
  return views;
}

function selectRange(views, fromMs, toMs) {
  const picked = [];
  for (const view of views) {
    if (view.start > toMs) {
      continue;
    }
    if (view.end < fromMs) {
      continue;
    }
    picked.push(view);
  }
  return picked;
}

function sortViews(views) {
  return views.sort((left, right) => {
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    if (left.end !== right.end) {
      return left.end - right.end;
    }
    return left.index - right.index;
  });
}

function doQuery(store, args) {
  if (!arity(args, 3)) {
    return ["ERR ARGS"];
  }
  const tid = parseIdent(args[0]);
  const fromMs = parseBoundedInt(args[1], 0, TIME_MAX);
  const toMs = parseBoundedInt(args[2], 0, TIME_MAX);
  if (tid === null || fromMs === null || toMs === null) {
    return ["ERR ARGS"];
  }
  if (fromMs > toMs) {
    return ["ERR RANGE"];
  }
  const track = store.find(tid);
  if (track === null) {
    return ["ERR NOENT"];
  }
  const picked = sortViews(selectRange(buildViews(track), fromMs, toMs));
  const lines = ["QUERY " + picked.length];
  for (const view of picked) {
    lines.push("CUE " + view.index + " " + view.start + " " + view.end + " " + view.text);
  }
  lines.push("END");
  return lines;
}

module.exports = { CueView, buildViews, selectRange, sortViews, doQuery };
