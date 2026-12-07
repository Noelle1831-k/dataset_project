"use strict";

const LIMITS = {
  canvasMin: 1,
  canvasMax: 8192,
  coordMin: 0,
  coordMax: 8191,
  frameMin: 1,
  frameMax: 8192,
  borderMax: 64,
  zorderMin: 0,
  zorderMax: 99,
};

function createLayout(ident, width, height) {
  return { ident, width, height, frames: new Map() };
}

function createFrame(photo, x, y, w, h, border, zorder) {
  return { photo, x, y, w, h, border, zorder };
}

function cloneFrame(frame) {
  return createFrame(frame.photo, frame.x, frame.y, frame.w, frame.h, frame.border, frame.zorder);
}

function frameArea(frame) {
  return frame.w * frame.h;
}

function ringPx(frame) {
  return frame.border * 2 * (frame.w + frame.h);
}

function centerOf(frame) {
  return [frame.x + Math.floor(frame.w / 2), frame.y + Math.floor(frame.h / 2)];
}

function canvasArea(layout) {
  return layout.width * layout.height;
}

function snapshotLayout(layout) {
  const copy = new Map();
  for (const [key, frame] of layout.frames.entries()) {
    copy.set(key, cloneFrame(frame));
  }
  return copy;
}

function frameFits(layout, x, y, w, h) {
  if (x < LIMITS.coordMin || y < LIMITS.coordMin) {
    return false;
  }
  return x + w <= layout.width && y + h <= layout.height;
}

function zorderConflict(layout, zorder, skip) {
  for (const frame of layout.frames.values()) {
    if (skip !== undefined && frame.photo === skip) {
      continue;
    }
    if (frame.zorder === zorder) {
      return frame.photo;
    }
  }
  return null;
}

function firstFreeZorder(layout) {
  const used = new Set();
  for (const frame of layout.frames.values()) {
    used.add(frame.zorder);
  }
  for (let slot = LIMITS.zorderMin; slot <= LIMITS.zorderMax; slot += 1) {
    if (!used.has(slot)) {
      return slot;
    }
  }
  return null;
}

module.exports = {
  LIMITS,
  createLayout,
  createFrame,
  cloneFrame,
  frameArea,
  ringPx,
  centerOf,
  canvasArea,
  snapshotLayout,
  frameFits,
  zorderConflict,
  firstFreeZorder,
};
