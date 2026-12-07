"use strict";

function keyValue(frame, sortkey) {
  if (sortkey === "x") {
    return frame.x;
  }
  if (sortkey === "y") {
    return frame.y;
  }
  if (sortkey === "area") {
    return frame.area();
  }
  if (sortkey === "border") {
    return frame.border;
  }
  return frame.id;
}

function compare(a, b, sortkey) {
  const ka = keyValue(a, sortkey);
  const kb = keyValue(b, sortkey);
  if (ka < kb) {
    return -1;
  }
  if (ka > kb) {
    return 1;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function sortFrames(frames, sortkey) {
  const out = frames.slice(0);
  let i = 1;
  while (i < out.length) {
    const cur = out[i];
    let j = i - 1;
    while (j >= 0) {
      if (compare(out[j], cur, sortkey) <= 0) {
        break;
      }
      out[j + 1] = out[j];
      j -= 1;
    }
    out[j + 1] = cur;
    i += 1;
  }
  return out;
}

function topK(frames, sortkey, k) {
  const ordered = sortFrames(frames, sortkey);
  if (k >= ordered.length) {
    return ordered;
  }
  if (k <= 0) {
    return [];
  }
  return ordered.slice(0, k);
}

function rankPosition(frames, fid, sortkey) {
  const ordered = sortFrames(frames, sortkey);
  let pos = 0;
  for (let i = 0; i < ordered.length; i += 1) {
    pos += 1;
    if (ordered[i].id === fid) {
      return pos;
    }
  }
  return 0;
}

function descending(frames, sortkey) {
  const ordered = sortFrames(frames, sortkey);
  const out = [];
  let i = ordered.length - 1;
  while (i >= 0) {
    out.push(ordered[i]);
    i -= 1;
  }
  return out;
}

module.exports = { keyValue, compare, sortFrames, topK, rankPosition, descending };
