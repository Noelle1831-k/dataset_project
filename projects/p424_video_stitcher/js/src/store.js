"use strict";

class Store {
  constructor() {
    this.clips = {};
    this.order = [];
    this.version = 0;
  }

  size() {
    return this.order.length;
  }

  has(cid) {
    return Object.prototype.hasOwnProperty.call(this.clips, cid);
  }

  get(cid) {
    if (!this.has(cid)) {
      return null;
    }
    return this.clips[cid];
  }

  indexOf(cid) {
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] === cid) {
        return i;
      }
    }
    return -1;
  }

  add(clip) {
    if (this.has(clip.id)) {
      return -1;
    }
    this.clips[clip.id] = clip;
    this.order.push(clip.id);
    this.version += 1;
    return this.order.length - 1;
  }

  remove(cid) {
    const pos = this.indexOf(cid);
    if (pos < 0) {
      return -1;
    }
    delete this.clips[cid];
    this.order.splice(pos, 1);
    this.version += 1;
    return pos;
  }

  move(cid, pos) {
    const cur = this.indexOf(cid);
    if (cur < 0 || pos < 0 || pos >= this.order.length) {
      return -1;
    }
    if (cur !== pos) {
      const token = this.order.splice(cur, 1)[0];
      this.order.splice(pos, 0, token);
      this.version += 1;
    }
    return pos;
  }

  ordered() {
    const out = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const cid = this.order[i];
      const clip = this.get(cid);
      if (clip !== null) {
        out.push(clip);
      }
    }
    return out;
  }

  snapshot() {
    const copies = {};
    for (let i = 0; i < this.order.length; i += 1) {
      const cid = this.order[i];
      const clip = this.clips[cid];
      copies[cid] = { id: clip.id, src: clip.src, dur: clip.dur, tier: clip.tier, trans: clip.trans };
    }
    return { clips: copies, order: this.order.slice(), version: this.version };
  }

  restore(snap) {
    this.clips = snap.clips;
    this.order = snap.order;
    this.version = snap.version;
  }
}

function baseOf(clip) {
  return Math.floor(clip.dur / (clip.tier + 1));
}

function overlapOf(left, right) {
  if (left === null || right === null) {
    return 0;
  }
  const small = Math.min(baseOf(left), baseOf(right));
  return Math.floor((small * (1 + right.trans)) / 4);
}

function costAt(store, pos) {
  const clips = store.ordered();
  if (pos < 0 || pos >= clips.length) {
    return 0;
  }
  const cur = clips[pos];
  const base = baseOf(cur);
  if (pos + 1 < clips.length) {
    return base + overlapOf(cur, clips[pos + 1]);
  }
  return base;
}

function totalOverlap(store) {
  const clips = store.ordered();
  let total = 0;
  for (let i = 0; i < clips.length - 1; i += 1) {
    total += overlapOf(clips[i], clips[i + 1]);
  }
  return total;
}

function makeClip(cid, src, dur, tier, trans) {
  return { id: cid, src: src, dur: dur, tier: tier, trans: trans };
}

module.exports = { Store, baseOf, overlapOf, costAt, totalOverlap, makeClip };
