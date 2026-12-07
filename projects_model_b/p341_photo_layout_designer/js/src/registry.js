"use strict";

const domain = require("./domain");

function createRegistry() {
  const layouts = new Map();
  let mutations = 0;
  let created = 0;

  function create(ident, width, height) {
    if (layouts.has(ident)) {
      return null;
    }
    const layout = domain.createLayout(ident, width, height);
    layouts.set(ident, layout);
    created += 1;
    return layout;
  }

  function get(ident) {
    const layout = layouts.get(ident);
    return layout === undefined ? null : layout;
  }

  function frame(layout, photo) {
    const found = layout.frames.get(photo);
    return found === undefined ? null : found;
  }

  function hasFrame(layout, photo) {
    return layout.frames.has(photo);
  }

  function put(layout, frameRecord) {
    layout.frames.set(frameRecord.photo, frameRecord);
    return frameRecord;
  }

  function drop(layout, photo) {
    return layout.frames.delete(photo);
  }

  function frameCount(layout) {
    return layout.frames.size;
  }

  function layoutCount() {
    return layouts.size;
  }

  function totalFrames() {
    let total = 0;
    for (const layout of layouts.values()) {
      total += layout.frames.size;
    }
    return total;
  }

  function touch() {
    mutations += 1;
    return mutations;
  }

  function stats() {
    return { layouts: layouts.size, created, mutations, frames: totalFrames() };
  }

  return {
    create, get, frame, hasFrame, put, drop,
    frameCount, layoutCount, totalFrames, touch, stats,
  };
}

module.exports = { createRegistry };
