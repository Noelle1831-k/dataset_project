"use strict";

const MAX_VIDEOS = 32;
const MAX_CUES = 256;

class Cue {
  constructor(index, start, end, text, trans, status) {
    this.index = index;
    this.start = start;
    this.end = end;
    this.text = text;
    this.trans = trans;
    this.status = status;
  }

  current_text() {
    if (this.status === "raw") {
      return this.text;
    }
    return this.trans;
  }

  duration() {
    return this.end - this.start;
  }
}

class Video {
  constructor(vid, src, dst, dur) {
    this.vid = vid;
    this.src = src;
    this.dst = dst;
    this.dur = dur;
    this.cues = new Map();
  }

  find(index) {
    const cue = this.cues.get(index);
    return cue === undefined ? undefined : cue;
  }

  count() {
    return this.cues.size;
  }

  sorted_cues() {
    const rows = Array.from(this.cues.values());
    rows.sort((a, b) => {
      if (a.start !== b.start) {
        return a.start - b.start;
      }
      return a.index - b.index;
    });
    return rows;
  }

  span_start() {
    const cues = this.sorted_cues();
    if (cues.length === 0) {
      return 0;
    }
    return cues[0].start;
  }

  span_end() {
    const cues = this.sorted_cues();
    if (cues.length === 0) {
      return 0;
    }
    return cues[cues.length - 1].end;
  }
}

function new_store() {
  return new Map();
}

function lookup(store, vid) {
  return store.get(vid);
}

function create_video(store, vid, src, dst, dur) {
  if (store.has(vid) || store.size >= MAX_VIDEOS) {
    return null;
  }
  const video = new Video(vid, src, dst, dur);
  store.set(vid, video);
  return video;
}

function insert_cue(video, cue) {
  if (video.cues.has(cue.index)) {
    return false;
  }
  if (video.cues.size >= MAX_CUES) {
    return false;
  }
  video.cues.set(cue.index, cue);
  return true;
}

function remove_cue(video, index) {
  return video.cues.delete(index);
}

function snapshot(cue) {
  return [cue.index, cue.start, cue.end, cue.text, cue.trans, cue.status];
}

function restore(video, snap) {
  const cue = new Cue(snap[0], snap[1], snap[2], snap[3], snap[4], snap[5]);
  video.cues.set(cue.index, cue);
  return cue;
}

module.exports = {
  MAX_VIDEOS,
  MAX_CUES,
  Cue,
  Video,
  new_store,
  lookup,
  create_video,
  insert_cue,
  remove_cue,
  snapshot,
  restore
};
