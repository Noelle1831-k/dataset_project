"use strict";
/* LIST filtering, range scans and deterministic row formatting. */

const parser = require("./parser");

function matches(video, selector, minimum) {
  if (selector !== "*" && video.lang !== selector) {
    return false;
  }
  if (video.score < minimum) {
    return false;
  }
  return true;
}

function scan_range(store, selector, minimum) {
  const found = [];
  for (const video of store.all_videos()) {
    if (matches(video, selector, minimum)) {
      found.push(video);
    }
  }
  return found;
}

function segment_window(video, lo, hi) {
  let total = 0;
  let idx = 0;
  while (idx < video.segs.length) {
    const seg = video.segs[idx];
    if (seg.start >= lo && seg.end <= hi) {
      total += 1;
    }
    idx += 1;
  }
  return total;
}

function format_video(video) {
  const flag = video.generated ? "1" : "0";
  return "VID " + video.vid + " " + video.lang + " " + video.dur + " " +
    video.seg_count() + " " + flag + " " + video.score;
}

function handle_list(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const selector = parser.parse_selector(args[0]);
  if (selector === null) {
    return ["ERR ARG"];
  }
  const minimum = parser.parse_int(args[1]);
  if (minimum === null || minimum < parser.BASE_MIN || minimum > parser.BASE_MAX) {
    return ["ERR ARG"];
  }
  const rows = scan_range(store, selector, minimum);
  const out = ["OK LIST " + rows.length];
  for (const video of rows) {
    out.push(format_video(video));
  }
  return out;
}

module.exports = { matches, scan_range, segment_window, format_video, handle_list };
