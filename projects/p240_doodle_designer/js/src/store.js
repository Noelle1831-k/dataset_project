"use strict";

const MAX_LAYERS = 128;
const MAX_STROKES = 1024;
const MAX_HISTORY = 64;

class Layer {
  constructor(id, name) {
    this.id = id;
    this.name = name;
  }
}

class Stroke {
  constructor(id, layer, x1, y1, x2, y2, width, opacity, color, ink) {
    this.id = id;
    this.layer = layer;
    this.x1 = x1;
    this.y1 = y1;
    this.x2 = x2;
    this.y2 = y2;
    this.width = width;
    this.opacity = opacity;
    this.color = color;
    this.ink = ink;
  }
}

class Doodle {
  constructor(width = 0, height = 0) {
    this.width = width;
    this.height = height;
    this.layers = [];
    this.strokes = [];
    this.history = [];
  }

  reset() {
    this.layers = [];
    this.strokes = [];
    this.history = [];
  }

  layerIndex(layerId) {
    let index = 0;
    while (index < this.layers.length) {
      if (this.layers[index].id === layerId) {
        return index;
      }
      index += 1;
    }
    return -1;
  }

  findLayer(layerId) {
    const index = this.layerIndex(layerId);
    if (index < 0) {
      return null;
    }
    return this.layers[index];
  }

  findStroke(strokeId) {
    let index = 0;
    while (index < this.strokes.length) {
      if (this.strokes[index].id === strokeId) {
        return this.strokes[index];
      }
      index += 1;
    }
    return null;
  }

  snapshot() {
    const layers = this.layers.map((layer) => new Layer(layer.id, layer.name));
    const strokes = this.strokes.map((stroke) => new Stroke(
      stroke.id, stroke.layer, stroke.x1, stroke.y1, stroke.x2,
      stroke.y2, stroke.width, stroke.opacity, stroke.color, stroke.ink));
    return { width: this.width, height: this.height, layers, strokes };
  }

  restore(snap) {
    this.width = snap.width;
    this.height = snap.height;
    this.layers = snap.layers;
    this.strokes = snap.strokes;
  }
}

module.exports = { MAX_LAYERS, MAX_STROKES, MAX_HISTORY, Layer, Stroke, Doodle };
