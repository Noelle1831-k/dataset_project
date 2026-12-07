"use strict";

const EDGE_SEP = "\u001f";

class Scene {
  constructor(sid, domain, title, duration, layers, complexity, tags) {
    this.sid = sid;
    this.domain = domain;
    this.title = title;
    this.duration = duration;
    this.layers = layers;
    this.complexity = complexity;
    this.tags = tags.slice();
    this.revision = 1;
  }

  copy() {
    const clone = new Scene(this.sid, this.domain, this.title, this.duration,
      this.layers, this.complexity, this.tags);
    clone.revision = this.revision;
    return clone;
  }
}

class Store {
  constructor() {
    this.scenes = new Map();
    this.edges = new Map();
  }

  has(sid) {
    return this.scenes.has(sid);
  }

  get(sid) {
    return this.scenes.get(sid);
  }

  put(scene) {
    this.scenes.set(scene.sid, scene);
  }

  remove(sid) {
    if (!this.scenes.has(sid)) {
      return false;
    }
    this.scenes.delete(sid);
    const dead = [];
    for (const key of this.edges.keys()) {
      const pair = key.split(EDGE_SEP);
      if (pair[0] === sid || pair[1] === sid) {
        dead.push(key);
      }
    }
    for (const key of dead) {
      this.edges.delete(key);
    }
    return true;
  }

  edgeKey(a, b) {
    return a + EDGE_SEP + b;
  }

  setEdge(a, b, weight) {
    this.edges.set(this.edgeKey(a, b), weight);
  }

  degree(sid) {
    let total = 0;
    for (const [key, weight] of this.edges) {
      const pair = key.split(EDGE_SEP);
      if (pair[0] === sid) {
        total += weight;
      } else if (pair[1] === sid) {
        total += weight;
      }
    }
    return total;
  }

  ids() {
    return Array.from(this.scenes.keys()).sort();
  }

  edgePairs() {
    const rows = [];
    for (const [key, weight] of this.edges) {
      const pair = key.split(EDGE_SEP);
      rows.push([pair[0], pair[1], weight]);
    }
    return rows;
  }

  snapshot() {
    const scenes = new Map();
    for (const [key, scene] of this.scenes) {
      scenes.set(key, scene.copy());
    }
    return { scenes, edges: new Map(this.edges) };
  }

  restore(snap) {
    this.scenes = new Map();
    for (const [key, scene] of snap.scenes) {
      this.scenes.set(key, scene.copy());
    }
    this.edges = new Map(snap.edges);
  }
}

module.exports = { Scene, Store, EDGE_SEP };
