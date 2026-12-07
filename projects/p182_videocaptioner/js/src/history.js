"use strict";

const store = require("./store");

function push(st, entry) {
  st.history.push(entry);
  while (st.history.length > store.MAX_HISTORY) {
    st.history.shift();
  }
}

function pushVideo(st, vid) {
  push(st, { kind: "VIDEO", vid: vid });
}

function pushCap(st, sid) {
  push(st, { kind: "CAP", sid: sid });
}

function pushDrop(st, seg) {
  push(st, { kind: "DROP", seg: seg });
}

function pushStyle(st, vid, font, size, color) {
  push(st, {
    kind: "STYLE",
    vid: vid,
    font: font,
    size: size,
    color: color
  });
}

function handleUndo(st) {
  if (st.history.length === 0) {
    return ["ERR UNDO"];
  }
  const entry = st.history.pop();
  if (entry.kind === "VIDEO") {
    store.dropVideo(st, entry.vid);
    return ["OK UNDO VIDEO " + entry.vid];
  }
  if (entry.kind === "CAP") {
    store.removeSegment(st, entry.sid);
    return ["OK UNDO CAP"];
  }
  if (entry.kind === "DROP") {
    store.insertSegment(st, entry.seg);
    return ["OK UNDO DROP"];
  }
  const video = store.getVideo(st, entry.vid);
  if (video === null) {
    return ["ERR NOVID"];
  }
  video.font = entry.font;
  video.size = entry.size;
  video.color = entry.color;
  return ["OK UNDO STYLE"];
}

module.exports = {
  push, pushVideo, pushCap, pushDrop, pushStyle, handleUndo
};
