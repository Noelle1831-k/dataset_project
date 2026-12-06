"use strict";

class Segment {
  constructor(sid, action, obj, count, start, end) {
    this.sid = sid;
    this.action = action;
    this.obj = obj;
    this.count = count;
    this.start = start;
    this.end = end;
  }

  span() {
    return this.end - this.start;
  }
}

class Video {
  constructor(vid, camera, kind, duration) {
    this.vid = vid;
    this.camera = camera;
    this.kind = kind;
    this.duration = duration;
    this.segs = [];
    this.moves = 0;
    this.path = 0;
    this.posx = 0;
    this.posy = 0;
  }

  totalObjects() {
    let total = 0;
    for (let i = 0; i < this.segs.length; i += 1) {
      total += this.segs[i].count;
    }
    return total;
  }

  segmentCount() {
    return this.segs.length;
  }
}

class Store {
  constructor() {
    this.videos = new Map();
    this.history = [];
    this.nextSid = 1;
  }

  find(vid) {
    if (this.videos.has(vid)) {
      return this.videos.get(vid);
    }
    return null;
  }

  exists(vid) {
    return this.videos.has(vid);
  }

  insert(video) {
    this.videos.set(video.vid, video);
  }

  remove(vid) {
    if (this.videos.has(vid)) {
      this.videos.delete(vid);
      return true;
    }
    return false;
  }

  allocateSid() {
    const sid = this.nextSid;
    this.nextSid = this.nextSid + 1;
    return sid;
  }

  videoCount() {
    return this.videos.size;
  }

  record(kind, vid, existed, snapshot) {
    this.history.push({ kind, vid, existed, snapshot });
    return this.history.length;
  }

  popHistory() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }
}

function cloneVideo(video) {
  if (video === null || video === undefined) {
    return null;
  }
  const copy = new Video(video.vid, video.camera, video.kind, video.duration);
  copy.moves = video.moves;
  copy.path = video.path;
  copy.posx = video.posx;
  copy.posy = video.posy;
  for (let i = 0; i < video.segs.length; i += 1) {
    const seg = video.segs[i];
    copy.segs.push(new Segment(seg.sid, seg.action, seg.obj, seg.count, seg.start, seg.end));
  }
  return copy;
}

function makeSegment(sid, action, obj, count, start, end) {
  return new Segment(sid, action, obj, count, start, end);
}

module.exports = { Segment, Video, Store, cloneVideo, makeSegment };
