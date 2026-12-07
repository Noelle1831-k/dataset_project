"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

const LEXICONS = {
  en: ["the", "and", "is", "to", "of", "you", "we", "this", "that", "with", "for", "from"],
  es: ["el", "y", "es", "a", "de", "tu", "nos", "este", "ese", "con", "para", "desde"],
  fr: ["le", "et", "est", "a", "de", "tu", "nous", "ce", "cette", "avec", "pour", "depuis"],
  de: ["der", "und", "ist", "zu", "von", "du", "wir", "dies", "das", "mit", "fur", "aus"]
};
const HASH_MOD = 1000009;
const HASH_SEED = 7;
const LEX_SIZE = 12;

function err(code) {
  return ["ERR " + code];
}

function hash_word(word) {
  let acc = HASH_SEED;
  for (let i = 0; i < word.length; i += 1) {
    acc = (acc * 31 + word.charCodeAt(i)) % HASH_MOD;
  }
  return acc;
}

function translate_word(word, lex) {
  const acc = hash_word(word);
  const slot = (acc + word.length) % LEX_SIZE;
  return lex[slot];
}

function translate_text(text, dst) {
  const lex = LEXICONS[dst];
  const out = [];
  const words = text.split(" ");
  for (let i = 0; i < words.length; i += 1) {
    out.push(translate_word(words[i], lex));
  }
  return out.join(" ");
}

function do_setup(state, args) {
  if (args.length !== 4) {
    return err("ARGC");
  }
  const vid = args[0];
  const src = args[1];
  const dst = args[2];
  if (!parser.valid_id(vid)) {
    return err("BAD_ID");
  }
  if (!parser.valid_lang(src) || !parser.valid_lang(dst)) {
    return err("LANG");
  }
  const dur = parser.parse_int(args[3]);
  if (dur === null) {
    return err("NUM");
  }
  if (dur <= 0 || dur > 3600000) {
    return err("RANGE");
  }
  if (store.lookup(state.store, vid) != null) {
    return err("DUP_VIDEO");
  }
  if (state.store.size >= store.MAX_VIDEOS) {
    return err("LIMIT");
  }
  store.create_video(state.store, vid, src, dst, dur);
  return ["OK SETUP " + vid + " " + src + " " + dst + " " + dur];
}

function do_add(state, args) {
  if (args.length < 5) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const index = parser.parse_index(args[1]);
  if (index === null) {
    return err("NUM");
  }
  const start = parser.parse_int(args[2]);
  const end = parser.parse_int(args[3]);
  if (start === null || end === null) {
    return err("NUM");
  }
  const text = parser.parse_text(args, 4);
  if (text === null) {
    return err("TEXT");
  }
  if (start < 0 || end <= start || end > video.dur) {
    return err("RANGE");
  }
  if (video.find(index) !== undefined) {
    return err("DUP_INDEX");
  }
  if (video.count() >= store.MAX_CUES) {
    return err("LIMIT");
  }
  const cue = new store.Cue(index, start, end, text, "", "raw");
  store.insert_cue(video, cue);
  history.push(state.history, {
    op: "ADD",
    vid: video.vid,
    before: [],
    after: [store.snapshot(cue)]
  });
  return ["OK ADD " + video.vid + " " + index];
}

function do_trans(state, args) {
  if (args.length < 3) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const index = parser.parse_index(args[1]);
  if (index === null) {
    return err("NUM");
  }
  const cue = video.find(index);
  if (cue === undefined) {
    return err("NO_CUE");
  }
  const text = parser.parse_text(args, 2);
  if (text === null) {
    return err("TEXT");
  }
  const before = store.snapshot(cue);
  cue.trans = text;
  cue.status = "manual";
  history.push(state.history, {
    op: "TRANS",
    vid: video.vid,
    before: [before],
    after: [store.snapshot(cue)]
  });
  return ["OK TRANS " + video.vid + " " + index + " manual"];
}

function do_edit(state, args) {
  if (args.length !== 4) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const index = parser.parse_index(args[1]);
  if (index === null) {
    return err("NUM");
  }
  const cue = video.find(index);
  if (cue === undefined) {
    return err("NO_CUE");
  }
  const start = parser.parse_int(args[2]);
  const end = parser.parse_int(args[3]);
  if (start === null || end === null) {
    return err("NUM");
  }
  if (start < 0 || end <= start || end > video.dur) {
    return err("RANGE");
  }
  const before = store.snapshot(cue);
  cue.start = start;
  cue.end = end;
  history.push(state.history, {
    op: "EDIT",
    vid: video.vid,
    before: [before],
    after: [store.snapshot(cue)]
  });
  return ["OK EDIT " + video.vid + " " + index + " " + start + " " + end];
}

function do_del(state, args) {
  if (args.length !== 2) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const index = parser.parse_index(args[1]);
  if (index === null) {
    return err("NUM");
  }
  const cue = video.find(index);
  if (cue === undefined) {
    return err("NO_CUE");
  }
  const before = store.snapshot(cue);
  store.remove_cue(video, index);
  history.push(state.history, {
    op: "DEL",
    vid: video.vid,
    before: [before],
    after: []
  });
  return ["OK DEL " + video.vid + " " + index];
}

function do_auto(state, args) {
  if (args.length !== 1) {
    return err("ARGC");
  }
  if (!parser.valid_id(args[0])) {
    return err("BAD_ID");
  }
  const video = store.lookup(state.store, args[0]);
  if (video === undefined) {
    return err("NO_VIDEO");
  }
  const before = [];
  const after = [];
  for (const cue of video.sorted_cues()) {
    if (cue.status !== "raw") {
      continue;
    }
    before.push(store.snapshot(cue));
    cue.trans = translate_text(cue.text, video.dst);
    cue.status = "auto";
    after.push(store.snapshot(cue));
  }
  if (before.length > 0) {
    history.push(state.history, { op: "AUTO", vid: video.vid, before: before, after: after });
  }
  return ["OK AUTO " + video.vid + " " + before.length];
}

module.exports = {
  LEXICONS,
  HASH_MOD,
  HASH_SEED,
  LEX_SIZE,
  err,
  hash_word,
  translate_word,
  translate_text,
  do_setup,
  do_add,
  do_trans,
  do_edit,
  do_del,
  do_auto
};
