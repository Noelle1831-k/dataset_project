"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");

const FORMATS = ["srt", "vtt", "txt"];

function err(code) {
  return ["ERR " + code];
}

function pad(value, width) {
  let text = String(value);
  while (text.length < width) {
    text = "0" + text;
  }
  return text;
}

function fmt_time(ms, comma) {
  const hours = Math.floor(ms / 3600000);
  const minutes = Math.floor((ms % 3600000) / 60000);
  const seconds = Math.floor((ms % 60000) / 1000);
  const millis = ms % 1000;
  const sep = comma ? "," : ".";
  return pad(hours, 2) + ":" + pad(minutes, 2) + ":" + pad(seconds, 2) + sep + pad(millis, 3);
}

function valid_format(fmt) {
  for (let i = 0; i < FORMATS.length; i += 1) {
    if (FORMATS[i] === fmt) {
      return true;
    }
  }
  return false;
}

function run_stats(state, args) {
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
  const cues = video.sorted_cues();
  const n = cues.length;
  let translated = 0;
  let chars = 0;
  let dur_sum = 0;
  let risk_sum = 0;
  const durs = [];
  for (const cue of cues) {
    if (cue.status !== "raw") {
      translated += 1;
    }
    chars += ranking.cue_chars(cue);
    const dur = cue.duration();
    dur_sum += dur;
    durs.push(dur);
    risk_sum += ranking.cue_risk(cue);
  }
  let coverage = 0;
  let mean = 0;
  let median = 0;
  if (n > 0) {
    coverage = Math.floor((translated * 10000) / n);
    mean = Math.floor(dur_sum / n);
    durs.sort((a, b) => a - b);
    median = durs[Math.floor((n - 1) / 2)];
  }
  const line = "STATS " + video.vid + " cues=" + n + " translated=" + translated +
    " coverage_bp=" + coverage + " chars=" + chars + " mean_ms=" + mean +
    " median_ms=" + median + " min_start=" + video.span_start() +
    " max_end=" + video.span_end() + " risk=" + risk_sum;
  return [line];
}

function run_export(state, args) {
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
  const fmt = args[1];
  if (!valid_format(fmt)) {
    return err("FORMAT");
  }
  const cues = video.sorted_cues();
  const lines = ["EXPORT " + video.vid + " " + fmt + " " + cues.length];
  if (fmt === "vtt") {
    lines.push("WEBVTT");
    lines.push("");
  }
  let pos = 1;
  for (const cue of cues) {
    const text = cue.current_text();
    if (fmt === "srt") {
      lines.push(String(pos));
      lines.push(fmt_time(cue.start, true) + " --> " + fmt_time(cue.end, true));
      lines.push(text);
      lines.push("");
    } else if (fmt === "vtt") {
      lines.push(fmt_time(cue.start, false) + " --> " + fmt_time(cue.end, false));
      lines.push(text);
      lines.push("");
    } else {
      lines.push(pos + " [" + fmt_time(cue.start, false) + " --> " + fmt_time(cue.end, false) + "] " + text);
    }
    pos += 1;
  }
  return lines;
}

module.exports = {
  FORMATS,
  err,
  pad,
  fmt_time,
  valid_format,
  run_stats,
  run_export
};
