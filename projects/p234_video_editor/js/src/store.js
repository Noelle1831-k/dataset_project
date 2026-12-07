"use strict";

const MAX_CLIPS = 1000;

class Clip {
  constructor(cid, start, duration, kind, gain) {
    this.cid = cid;
    this.start = start;
    this.duration = duration;
    this.kind = kind;
    this.gain = gain;
    this.filter = "none";
    this.intensity = 0;
    this.overlays = 0;
  }

  copy() {
    const clone = new Clip(this.cid, this.start, this.duration, this.kind, this.gain);
    clone.filter = this.filter;
    clone.intensity = this.intensity;
    clone.overlays = this.overlays;
    return clone;
  }

  end() {
    return this.start + this.duration;
  }
}

class Store {
  constructor() {
    this.clips = [];
  }

  count() {
    return this.clips.length;
  }

  findIndex(cid) {
    return this.clips.findIndex((clip) => clip.cid === cid);
  }

  find(cid) {
    const index = this.findIndex(cid);
    return index < 0 ? null : this.clips[index];
  }

  insert(clip) {
    if (this.clips.length >= MAX_CLIPS) {
      return false;
    }
    this.clips.push(clip);
    return true;
  }

  removeAt(index) {
    if (index < 0 || index >= this.clips.length) {
      return false;
    }
    this.clips.splice(index, 1);
    return true;
  }

  clone() {
    const fresh = new Store();
    fresh.clips = this.clips.map((clip) => clip.copy());
    return fresh;
  }

  replaceWith(other) {
    this.clips = other.clips.map((clip) => clip.copy());
  }
}

module.exports = { MAX_CLIPS, Clip, Store };
