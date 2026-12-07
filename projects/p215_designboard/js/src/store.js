"use strict";

class Canvas {
  constructor() {
    this.width = 0;
    this.height = 0;
    this.elements = new Map();
    this.order = [];
    this.links = new Map();
    this.linkCount = 0;
    this.nextLayer = 0;
  }

  ready() {
    return this.width > 0 && this.height > 0;
  }

  reset(width, height) {
    this.width = width;
    this.height = height;
    this.elements = new Map();
    this.order = [];
    this.links = new Map();
    this.linkCount = 0;
    this.nextLayer = 0;
  }

  get(ident) {
    return this.elements.get(ident);
  }

  has(ident) {
    return this.elements.has(ident);
  }

  insert(elem) {
    this.elements.set(elem.id, elem);
    this.order.push(elem.id);
    this.nextLayer += 1;
  }

  remove(ident) {
    if (!this.elements.has(ident)) {
      return 0;
    }
    this.elements.delete(ident);
    const keep = [];
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] !== ident) {
        keep.push(this.order[i]);
      }
    }
    this.order = keep;
    let dropped = 0;
    const sources = Array.from(this.links.keys());
    for (let i = 0; i < sources.length; i += 1) {
      const src = sources[i];
      const targets = this.links.get(src);
      const keys = Array.from(targets.keys());
      for (let j = 0; j < keys.length; j += 1) {
        const dst = keys[j];
        if (src === ident || dst === ident) {
          targets.delete(dst);
          dropped += 1;
        }
      }
      if (targets.size === 0) {
        this.links.delete(src);
      }
    }
    this.linkCount = countLinkPairs(this.links);
    return dropped;
  }

  addLink(src, dst) {
    let targets = this.links.get(src);
    if (targets === undefined) {
      targets = new Map();
      this.links.set(src, targets);
    }
    if (targets.has(dst)) {
      return false;
    }
    targets.set(dst, true);
    this.linkCount += 1;
    return true;
  }

  hasLink(src, dst) {
    const targets = this.links.get(src);
    if (targets === undefined) {
      return false;
    }
    return targets.has(dst);
  }

  outDegree(ident) {
    const targets = this.links.get(ident);
    if (targets === undefined) {
      return 0;
    }
    return targets.size;
  }

  inDegree(ident) {
    let total = 0;
    const sources = Array.from(this.links.keys());
    for (let i = 0; i < sources.length; i += 1) {
      const targets = this.links.get(sources[i]);
      if (targets.has(ident)) {
        total += 1;
      }
    }
    return total;
  }

  snapshotElements() {
    const copy = new Map();
    const keys = Array.from(this.elements.keys());
    for (let i = 0; i < keys.length; i += 1) {
      const source = this.elements.get(keys[i]);
      copy.set(keys[i], Object.assign({}, source));
    }
    return copy;
  }

  restoreElements(copy) {
    this.elements = new Map();
    const keys = Array.from(copy.keys());
    for (let i = 0; i < keys.length; i += 1) {
      const source = copy.get(keys[i]);
      this.elements.set(keys[i], Object.assign({}, source));
    }
  }
}

function buildElement(id, kind, x, y, w, h, layer) {
  return { id, kind, x, y, w, h, style: 0, layer };
}

function cloneLinks(links) {
  const copy = new Map();
  const sources = Array.from(links.keys());
  for (let i = 0; i < sources.length; i += 1) {
    const targets = links.get(sources[i]);
    const inner = new Map();
    const keys = Array.from(targets.keys());
    for (let j = 0; j < keys.length; j += 1) {
      inner.set(keys[j], true);
    }
    copy.set(sources[i], inner);
  }
  return copy;
}

function countLinkPairs(links) {
  let total = 0;
  const sources = Array.from(links.keys());
  for (let i = 0; i < sources.length; i += 1) {
    total += links.get(sources[i]).size;
  }
  return total;
}

module.exports = { Canvas, buildElement, cloneLinks, countLinkPairs };
