"use strict";

const OVR_SLOTS = 30;

class Verb {
  constructor(vid, lang, inf, group, stem) {
    this.vid = vid;
    this.lang = lang;
    this.inf = inf;
    this.group = group;
    this.stem = stem;
    this.ovr = new Array(OVR_SLOTS).fill("");
  }

  clone() {
    const copy = new Verb(this.vid, this.lang, this.inf, this.group, this.stem);
    copy.ovr = this.ovr.slice();
    return copy;
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  has(vid) {
    return this.items.has(vid);
  }

  get(vid) {
    const found = this.items.get(vid);
    return found === undefined ? null : found;
  }

  put(verb) {
    this.items.set(verb.vid, verb);
  }

  remove(vid) {
    return this.items.delete(vid);
  }

  size() {
    return this.items.size;
  }

  ids() {
    return Array.from(this.items.keys()).sort();
  }

  allVerbs() {
    const out = [];
    const keys = this.ids();
    for (let i = 0; i < keys.length; i += 1) {
      out.push(this.items.get(keys[i]));
    }
    return out;
  }

  langIds() {
    const found = [];
    const keys = this.ids();
    for (let i = 0; i < keys.length; i += 1) {
      const lang = this.items.get(keys[i]).lang;
      if (found.indexOf(lang) === -1) {
        found.push(lang);
      }
    }
    return found;
  }
}

module.exports = { OVR_SLOTS, Verb, Store };
