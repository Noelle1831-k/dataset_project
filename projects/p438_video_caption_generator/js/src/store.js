"use strict";
/* Core entity containers, lookup helpers and full-state clone/restore. */

const MAX_VIDEOS = 64;
const MAX_SEGMENTS = 32;
const CAPTION_LOCK = 1;

class Video {
  constructor(vid, dur, lang, base) {
    this.vid = vid;
    this.dur = dur;
    this.lang = lang;
    this.base = base;
    this.segs = [];
    this.generated = false;
    this.score = 0;
    this.lines = 0;
    this.cues = [];
  }

  seg_count() {
    return this.segs.length;
  }

  sorted_segs() {
    const copy = this.segs.slice();
    copy.sort((a, b) => a.start - b.start || a.end - b.end);
    return copy;
  }
}

class Store {
  constructor() {
    this.videos = new Map();
  }

  count() {
    return this.videos.size;
  }

  at_capacity() {
    return this.videos.size >= MAX_VIDEOS;
  }

  has(vid) {
    return this.videos.has(vid);
  }

  get(vid) {
    return this.videos.get(vid);
  }

  put(video) {
    this.videos.set(video.vid, video);
    return video;
  }

  drop(vid) {
    return this.videos.delete(vid);
  }

  ids() {
    const keys = Array.from(this.videos.keys());
    keys.sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
    return keys;
  }

  all_videos() {
    return this.ids().map((vid) => this.videos.get(vid));
  }
}

function new_store() {
  return new Store();
}

function clone_video(video) {
  const copy = new Video(video.vid, video.dur, video.lang, video.base);
  copy.segs = video.segs.map((seg) => ({ start: seg.start, end: seg.end, text: seg.text }));
  copy.generated = video.generated;
  copy.score = video.score;
  copy.lines = video.lines;
  copy.cues = video.cues.map((cue) => ({
    seg: cue.seg, start: cue.start, end: cue.end, line: cue.line, text: cue.text,
  }));
  return copy;
}

function clone_store(store) {
  const snapshot = new Store();
  for (const vid of store.ids()) {
    snapshot.videos.set(vid, clone_video(store.videos.get(vid)));
  }
  return snapshot;
}

function restore_store(store, snapshot) {
  store.videos = new Map();
  for (const vid of snapshot.ids()) {
    store.videos.set(vid, clone_video(snapshot.videos.get(vid)));
  }
  return store.count();
}

module.exports = {
  MAX_VIDEOS, MAX_SEGMENTS, CAPTION_LOCK, Video, Store, new_store,
  clone_video, clone_store, restore_store,
};
