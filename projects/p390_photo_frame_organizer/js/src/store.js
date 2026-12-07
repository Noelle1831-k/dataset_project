"use strict";

const { isLowerIdent } = require("./parser");

const MAX_FRAMES = 4096;
const MAX_CATS = 512;
const MAX_TAGS = 8192;

class Frame {
  constructor(fid, name, category, width, height, rating) {
    this.fid = fid;
    this.name = name;
    this.category = category;
    this.width = width;
    this.height = height;
    this.rating = rating;
    this.tags = [];
  }

  hasTag(tag) {
    return this.tags.includes(tag);
  }

  addTag(tag) {
    if (this.hasTag(tag)) {
      return false;
    }
    this.tags.push(tag);
    return true;
  }

  dropTag(tag) {
    if (!this.hasTag(tag)) {
      return false;
    }
    this.tags = this.tags.filter((t) => t !== tag);
    return true;
  }
}

class Category {
  constructor(name, theme) {
    this.name = name;
    this.theme = theme;
    this.frames = 0;
  }
}

class Store {
  constructor() {
    this.frames = new Map();
    this.order = [];
    this.categories = new Map();
    this.catOrder = [];
    this.tagsTotal = 0;
    this.applied = 0;
    this.photos = new Map();
  }

  frameCount() {
    return this.order.length;
  }

  catCount() {
    return this.catOrder.length;
  }

  getFrame(fid) {
    if (this.frames.has(fid)) {
      return this.frames.get(fid);
    }
    return null;
  }

  getCategory(name) {
    if (this.categories.has(name)) {
      return this.categories.get(name);
    }
    return null;
  }

  putFrame(frame) {
    if (this.frames.has(frame.fid)) {
      return false;
    }
    if (this.order.length >= MAX_FRAMES) {
      return false;
    }
    this.frames.set(frame.fid, frame);
    this.order.push(frame.fid);
    const cat = this.getCategory(frame.category);
    if (cat !== null) {
      cat.frames += 1;
    }
    return true;
  }

  removeFrame(fid) {
    const frame = this.getFrame(fid);
    if (frame === null) {
      return null;
    }
    this.frames.delete(fid);
    this.order = this.order.filter((x) => x !== fid);
    const cat = this.getCategory(frame.category);
    if (cat !== null && cat.frames > 0) {
      cat.frames -= 1;
    }
    this.tagsTotal -= frame.tags.length;
    return frame;
  }

  putCategory(category) {
    if (this.categories.has(category.name)) {
      return false;
    }
    if (this.catOrder.length >= MAX_CATS) {
      return false;
    }
    this.categories.set(category.name, category);
    this.catOrder.push(category.name);
    return true;
  }

  removeCategory(name) {
    const cat = this.getCategory(name);
    if (cat === null) {
      return null;
    }
    this.categories.delete(name);
    this.catOrder = this.catOrder.filter((x) => x !== name);
    return cat;
  }

  allFrames() {
    const result = [];
    for (const fid of this.order) {
      const frame = this.frames.get(fid);
      if (frame !== undefined) {
        result.push(frame);
      }
    }
    return result;
  }

  alive(fid) {
    return isLowerIdent(fid) && this.frames.has(fid);
  }
}

module.exports = { Frame, Category, Store, MAX_FRAMES, MAX_CATS, MAX_TAGS };
