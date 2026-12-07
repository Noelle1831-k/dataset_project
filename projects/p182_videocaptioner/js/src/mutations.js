"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function handleVideo(st, rest) {
  const parts = parser.splitHead(rest, 3);
  if (parts === null) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const title = parser.parseName(parts[1]);
  const duration = parser.parseDuration(parts[2]);
  if (vid === null || title === null) {
    return ["ERR ID"];
  }
  if (duration === null) {
    return ["ERR DUR"];
  }
  if (store.getVideo(st, vid) !== null) {
    return ["ERR DUP"];
  }
  if (st.order.length >= store.MAX_VIDEOS) {
    return ["ERR FULL"];
  }
  store.addVideo(st, new store.Video(vid, title, duration));
  history.pushVideo(st, vid);
  return ["OK VIDEO " + vid + " " + duration];
}

function handleCap(st, rest) {
  const parts = parser.splitHead(rest, 4);
  if (parts === null) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const video = store.getVideo(st, vid);
  if (video === null) {
    return ["ERR NOVID"];
  }
  const span = parser.parseRange(parts[1], parts[2], video.duration);
  if (span === null) {
    return ["ERR RANGE"];
  }
  const text = parser.cleanText(parts[3]);
  if (text === null) {
    return ["ERR TEXT"];
  }
  if (st.segCount >= store.MAX_SEGS) {
    return ["ERR FULL"];
  }
  const seg = new store.Segment(st.nextSid, video.vid, span[0], span[1], text);
  st.nextSid += 1;
  store.insertSegment(st, seg);
  history.pushCap(st, seg.sid);
  return ["OK CAP " + seg.sid + " " + seg.start + " " + seg.end];
}

function handleDrop(st, rest) {
  const parts = parser.tokens(rest);
  if (parts.length !== 1) {
    return ["ERR ARGS"];
  }
  const sid = parser.parseIntStrict(parts[0]);
  if (sid === null || sid <= 0) {
    return ["ERR ARGS"];
  }
  const seg = store.removeSegment(st, sid);
  if (seg === null) {
    return ["ERR NOSEG"];
  }
  history.pushDrop(st, seg);
  return ["OK DROP " + sid];
}

function handleStyle(st, rest) {
  const parts = parser.tokens(rest);
  if (parts.length !== 4) {
    return ["ERR ARGS"];
  }
  const vid = parser.parseName(parts[0]);
  const video = store.getVideo(st, vid);
  if (video === null) {
    return ["ERR NOVID"];
  }
  const font = parser.parseStyleToken(parts[1]);
  const size = parser.parseIntStrict(parts[2]);
  const color = parser.parseStyleToken(parts[3]);
  if (font === null || color === null) {
    return ["ERR ID"];
  }
  if (size === null || size < parser.MIN_SIZE || size > parser.MAX_SIZE) {
    return ["ERR ARGS"];
  }
  history.pushStyle(st, vid, video.font, video.size, video.color);
  video.font = font;
  video.size = size;
  video.color = color;
  return ["OK STYLE " + font + " " + size + " " + color];
}

module.exports = { handleVideo, handleCap, handleDrop, handleStyle };
