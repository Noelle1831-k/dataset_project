"use strict";
/* Create/update/delete transitions plus the caption generation trigger. */

const parser = require("./parser");
const ranking = require("./ranking");
const storeMod = require("./store");

function error(code) {
  return ["ERR " + code];
}

function handle_add(store, args) {
  if (args.length !== 4) {
    return error("SYNTAX");
  }
  const vid = args[0];
  const durTok = args[1];
  const lang = args[2];
  const baseTok = args[3];
  if (!parser.valid_id(vid)) {
    return error("ID");
  }
  if (!parser.valid_lang(lang)) {
    return error("LANG");
  }
  const dur = parser.parse_int(durTok);
  if (dur === null) {
    return error("SYNTAX");
  }
  if (dur < parser.DUR_MIN || dur > parser.DUR_MAX) {
    return error("RANGE");
  }
  const base = parser.parse_int(baseTok);
  if (base === null) {
    return error("SYNTAX");
  }
  if (base < parser.BASE_MIN || base > parser.BASE_MAX) {
    return error("RANGE");
  }
  if (store.has(vid)) {
    return error("DUP_ID");
  }
  if (store.at_capacity()) {
    return error("CAPACITY");
  }
  store.put(new storeMod.Video(vid, dur, lang, base));
  return ["OK ADD " + vid];
}

function handle_seg(store, args) {
  if (args.length < 4) {
    return error("SYNTAX");
  }
  const vid = args[0];
  const video = store.get(vid);
  if (video === undefined) {
    return error("UNKNOWN_VIDEO");
  }
  if (video.generated) {
    return error("STATE");
  }
  if (video.segs.length >= storeMod.MAX_SEGMENTS) {
    return error("CAPACITY");
  }
  const start = parser.parse_int(args[1]);
  const end = parser.parse_int(args[2]);
  if (start === null || end === null) {
    return error("SYNTAX");
  }
  if (start < 0 || end > video.dur) {
    return error("RANGE");
  }
  if (end - start < parser.SEG_MIN_MS) {
    return error("RANGE");
  }
  const text = parser.parse_words(args.slice(3));
  if (text === null) {
    return error("TEXT");
  }
  for (const seg of video.segs) {
    if (start < seg.end && end > seg.start) {
      return error("OVERLAP");
    }
  }
  video.segs.push({ start, end, text });
  video.segs = video.sorted_segs();
  return ["OK SEG " + vid + " " + video.segs.length];
}

function handle_gen(store, args) {
  if (args.length !== 1) {
    return error("SYNTAX");
  }
  const video = store.get(args[0]);
  if (video === undefined) {
    return error("UNKNOWN_VIDEO");
  }
  if (!video.segs.length || video.generated) {
    return error("STATE");
  }
  const built = ranking.build_captions(video);
  video.cues = built.cues;
  video.score = built.score;
  video.lines = built.lines;
  video.generated = true;
  const out = ["OK GEN " + video.vid + " " + video.seg_count() + " " + built.lines + " " + built.score];
  for (const cue of built.cues) {
    out.push("CUE " + cue.seg + " " + cue.start + " " + cue.end + " " + cue.line + " " + cue.text);
  }
  return out;
}

function handle_del(store, args) {
  if (args.length !== 1) {
    return error("SYNTAX");
  }
  const vid = args[0];
  if (!store.has(vid)) {
    return error("UNKNOWN_VIDEO");
  }
  store.drop(vid);
  return ["OK DEL " + vid];
}

const MUTATING = ["ADD", "SEG", "GEN", "DEL"];

function apply(store, history, cmd, args) {
  history.push(store);
  let rows;
  if (cmd === "ADD") {
    rows = handle_add(store, args);
  } else if (cmd === "SEG") {
    rows = handle_seg(store, args);
  } else if (cmd === "GEN") {
    rows = handle_gen(store, args);
  } else {
    rows = handle_del(store, args);
  }
  if (rows.length && rows[0].startsWith("ERR")) {
    history.discard();
  }
  return rows;
}

module.exports = { error, handle_add, handle_seg, handle_gen, handle_del, MUTATING, apply };
