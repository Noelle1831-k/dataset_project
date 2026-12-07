"use strict";

const MAX_VIDEOS = 32;
const MAX_FRAMES = 256;
const MAX_HISTORY = 16;
const BRIGHT_DELTA = 18;
const MOTION_SPIKE = 60;
const HUE_DELTA = 45;

class Frame {
  constructor(ts, brightness, motion, hue) {
    this.ts = ts;
    this.brightness = brightness;
    this.motion = motion;
    this.hue = hue;
  }

  clone() {
    return new Frame(this.ts, this.brightness, this.motion, this.hue);
  }
}

class Video {
  constructor(ident, title, duration) {
    this.ident = ident;
    this.title = title;
    this.duration = duration;
    this.frames = [];
  }

  clone() {
    const item = new Video(this.ident, this.title, this.duration);
    item.frames = this.frames.map((frame) => frame.clone());
    return item;
  }
}

class Scene {
  constructor(start, end, count, avgBrightness, peakMotion, avgHue) {
    this.start = start;
    this.end = end;
    this.count = count;
    this.avgBrightness = avgBrightness;
    this.peakMotion = peakMotion;
    this.avgHue = avgHue;
  }

  span() {
    return this.end - this.start + 1;
  }
}

class Store {
  constructor() {
    this.videos = [];
    this.history = [];
  }

  findVideo(ident) {
    for (const video of this.videos) {
      if (video.ident === ident) {
        return video;
      }
    }
    return null;
  }

  findFrame(video, ts) {
    for (const frame of video.frames) {
      if (frame.ts === ts) {
        return frame;
      }
    }
    return null;
  }

  snapshot() {
    return this.videos.map((video) => video.clone());
  }

  restore(snap) {
    this.videos = snap.map((video) => video.clone());
  }
}

function hueDistance(a, b) {
  let diff = Math.abs(a - b);
  if (diff > 180) {
    diff = 360 - diff;
  }
  return diff;
}

function buildScenes(video) {
  const frames = video.frames.slice().sort((a, b) => a.ts - b.ts);
  if (frames.length === 0) {
    return [];
  }
  const starts = [];
  for (let i = 0; i < frames.length; i += 1) {
    if (i === 0) {
      starts.push(i);
      continue;
    }
    const frame = frames[i];
    const prev = frames[i - 1];
    const brightChange = Math.abs(frame.brightness - prev.brightness) >= BRIGHT_DELTA;
    let changed = brightChange || frame.motion >= MOTION_SPIKE;
    changed = changed || hueDistance(frame.hue, prev.hue) >= HUE_DELTA;
    if (changed) {
      starts.push(i);
    }
  }
  const scenes = [];
  for (let pos = 0; pos < starts.length; pos += 1) {
    const beginIndex = starts[pos];
    const endIndex = pos + 1 < starts.length ? starts[pos + 1] - 1 : frames.length - 1;
    const chunk = frames.slice(beginIndex, endIndex + 1);
    const begin = chunk[0].ts;
    let finish = video.duration - 1;
    if (pos + 1 < starts.length) {
      finish = frames[starts[pos + 1]].ts - 1;
    }
    const totalBright = chunk.reduce((sum, frame) => sum + frame.brightness, 0);
    const totalHue = chunk.reduce((sum, frame) => sum + frame.hue, 0);
    const peak = chunk.reduce((top, frame) => Math.max(top, frame.motion), 0);
    scenes.push(new Scene(begin, finish, chunk.length, Math.floor(totalBright / chunk.length),
      peak, Math.floor(totalHue / chunk.length)));
  }
  return scenes;
}

module.exports = {
  MAX_VIDEOS, MAX_FRAMES, MAX_HISTORY, BRIGHT_DELTA, MOTION_SPIKE, HUE_DELTA,
  Frame, Video, Scene, Store, hueDistance, buildScenes,
};
