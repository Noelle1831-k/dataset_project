"use strict";

const { Err, in_range, need_id } = require("./parser");

const MAX_DIM = 64;
const MAX_IMAGES = 32;

class Image {
  constructor(imageId, width, height, seed) {
    this.imageId = imageId;
    this.width = width;
    this.height = height;
    this.pixels = [];
    this.mask = [];
    this.replaceColor = 255;
    this.bgTone = 0;
    for (let row = 0; row < height; row += 1) {
      for (let col = 0; col < width; col += 1) {
        const tone = (row * 61 + col * 37 + seed * 13) % 256;
        this.pixels.push(tone);
        this.mask.push(0);
      }
    }
  }

  clone() {
    const other = Object.create(Image.prototype);
    other.imageId = this.imageId;
    other.width = this.width;
    other.height = this.height;
    other.pixels = this.pixels.slice();
    other.mask = this.mask.slice();
    other.replaceColor = this.replaceColor;
    other.bgTone = this.bgTone;
    return other;
  }

  index(x, y) {
    return y * this.width + x;
  }

  subjectCount() {
    let total = 0;
    for (let i = 0; i < this.mask.length; i += 1) {
      if (this.mask[i] === 0) {
        total += 1;
      }
    }
    return total;
  }

  backgroundCount() {
    return this.mask.length - this.subjectCount();
  }
}

class Store {
  constructor() {
    this.order = [];
    this.images = new Map();
  }

  lookup(imageId) {
    need_id(imageId);
    const image = this.images.get(imageId);
    if (image === undefined) {
      throw new Err("NOTFOUND", imageId);
    }
    return image;
  }

  create(imageId, width, height, seed) {
    need_id(imageId);
    if (this.images.has(imageId)) {
      throw new Err("EXISTS", imageId);
    }
    if (this.order.length >= MAX_IMAGES) {
      throw new Err("RANGE");
    }
    in_range(width, 1, MAX_DIM);
    in_range(height, 1, MAX_DIM);
    in_range(seed, 0, 1000);
    const image = new Image(imageId, width, height, seed);
    this.images.set(imageId, image);
    this.order.push(imageId);
    return image;
  }

  restore(image) {
    if (!this.images.has(image.imageId)) {
      this.order.push(image.imageId);
    }
    this.images.set(image.imageId, image);
  }

  discard(imageId) {
    if (this.images.has(imageId)) {
      this.images.delete(imageId);
      this.order = this.order.filter((item) => item !== imageId);
    }
  }

  count() {
    return this.order.length;
  }
}

function corners_tone(image) {
  const w = image.width;
  const h = image.height;
  const a = image.pixels[image.index(0, 0)];
  const b = image.pixels[image.index(w - 1, 0)];
  const c = image.pixels[image.index(0, h - 1)];
  const d = image.pixels[image.index(w - 1, h - 1)];
  return Math.floor((a + b + c + d) / 4);
}

function bbox_of(image) {
  let x1 = image.width;
  let y1 = image.height;
  let x2 = -1;
  let y2 = -1;
  for (let y = 0; y < image.height; y += 1) {
    for (let x = 0; x < image.width; x += 1) {
      if (image.mask[image.index(x, y)] !== 0) {
        continue;
      }
      if (x < x1) {
        x1 = x;
      }
      if (y < y1) {
        y1 = y;
      }
      if (x > x2) {
        x2 = x;
      }
      if (y > y2) {
        y2 = y;
      }
    }
  }
  if (x2 < 0) {
    return null;
  }
  return [x1, y1, x2, y2];
}

module.exports = { Image, Store, corners_tone, bbox_of, MAX_DIM, MAX_IMAGES };
