"use strict";
/* Caption wrapping, confidence scoring and deterministic TOP-K ranking. */

const parser = require("./parser");
const CHARS_PER_SEC = 18;
const FIT_FULL = 10000;
const TOP_LIMIT = 50;

function char_budget(ms) {
  return Math.floor((ms * CHARS_PER_SEC) / 1000);
}

function wrap_words(text, budget) {
  const width = budget > 0 ? budget : 1;
  const words = text.split(" ");
  const lines = [];
  let current = "";
  for (const word of words) {
    if (!current) {
      current = word;
      continue;
    }
    if (current.length + 1 + word.length <= width) {
      current = current + " " + word;
    } else {
      lines.push(current);
      current = word;
    }
  }
  if (current) {
    lines.push(current);
  }
  return lines;
}

function segment_confidence(base, chars, budget) {
  let fit = FIT_FULL;
  if (chars > budget) {
    fit = Math.floor((budget * FIT_FULL) / chars);
  }
  return Math.floor((base * fit) / FIT_FULL);
}

function build_captions(video) {
  const cues = [];
  let conf_sum = 0;
  let line_total = 0;
  let index = 0;
  for (const seg of video.sorted_segs()) {
    index += 1;
    const span = seg.end - seg.start;
    const budget = char_budget(span);
    const chars = seg.text.length;
    conf_sum += segment_confidence(video.base, chars, budget);
    const wrapped = wrap_words(seg.text, budget);
    for (let number = 1; number <= wrapped.length; number += 1) {
      cues.push({
        seg: index, start: seg.start, end: seg.end,
        line: number, text: wrapped[number - 1],
      });
      line_total += 1;
    }
  }
  const score = Math.floor(conf_sum / video.segs.length);
  return { cues, score, lines: line_total };
}

function rank_videos(store, k) {
  const pool = store.all_videos().filter((video) => video.generated);
  pool.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.lines !== b.lines) {
      return b.lines - a.lines;
    }
    return a.vid < b.vid ? -1 : a.vid > b.vid ? 1 : 0;
  });
  return pool.slice(0, k);
}

function handle_top(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const k = parser.parse_int(args[0]);
  if (k === null || k < 1 || k > TOP_LIMIT) {
    return ["ERR ARG"];
  }
  const ranked = rank_videos(store, k);
  const out = ["OK TOP " + ranked.length];
  let position = 0;
  for (const video of ranked) {
    position += 1;
    out.push("RANK " + position + " " + video.vid + " " + video.score + " " + video.lines);
  }
  return out;
}

module.exports = {
  CHARS_PER_SEC, FIT_FULL, TOP_LIMIT, char_budget, wrap_words,
  segment_confidence, build_captions, rank_videos, handle_top,
};
