"use strict";

// Domain constants, immutable frame factories, and ordering rules.
const STYLE_BONUS = { classic: 100, modern: 200, artistic: 300 };
const EFFECT_BONUS = { none: 0, shadow: 50, vignette: 75 };
const WIDTH_MIN = 1;
const WIDTH_MAX = 2000;
const BORDER_MIN = 0;
const BORDER_MAX = 500;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function frameScore(width, border, style, effect) {
  return width * 2 + border * 3 + STYLE_BONUS[style] + EFFECT_BONUS[effect];
}

function buildFrame(frameId, style, width, border, effect) {
  if (!Object.prototype.hasOwnProperty.call(STYLE_BONUS, style) ||
      !Object.prototype.hasOwnProperty.call(EFFECT_BONUS, effect)) {
    throw new DomainError("ARG");
  }
  if (!Number.isInteger(width) || width < WIDTH_MIN || width > WIDTH_MAX ||
      !Number.isInteger(border) || border < BORDER_MIN || border > BORDER_MAX) {
    throw new DomainError("ARG");
  }
  return {
    frameId, style, width, border, effect,
    score() { return frameScore(this.width, this.border, this.style, this.effect); },
    withField(key, value) {
      if (key === "style" && !Object.prototype.hasOwnProperty.call(STYLE_BONUS, value)) {
        throw new DomainError("ARG");
      }
      if (key === "effect" && !Object.prototype.hasOwnProperty.call(EFFECT_BONUS, value)) {
        throw new DomainError("ARG");
      }
      if (key === "width" && (value < WIDTH_MIN || value > WIDTH_MAX)) throw new DomainError("ARG");
      if (key === "border" && (value < BORDER_MIN || value > BORDER_MAX)) throw new DomainError("ARG");
      if (!["style", "width", "border", "effect"].includes(key)) throw new DomainError("ARG");
      return buildFrame(this.frameId, key === "style" ? value : this.style,
        key === "width" ? value : this.width, key === "border" ? value : this.border,
        key === "effect" ? value : this.effect);
    },
    row() {
      return `${this.frameId} style=${this.style} width=${this.width} border=${this.border} effect=${this.effect} score=${this.score()}`;
    },
  };
}

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function sortFrames(frames, key) {
  const ordered = frames.slice();
  if (key === "id") return ordered.sort((a, b) => compareIds(a.frameId, b.frameId));
  if (key === "border") return ordered.sort((a, b) => b.border - a.border || compareIds(a.frameId, b.frameId));
  if (key === "width") return ordered.sort((a, b) => b.width - a.width || compareIds(a.frameId, b.frameId));
  return ordered.sort((a, b) => b.score() - a.score() || b.width - a.width || compareIds(a.frameId, b.frameId));
}

module.exports = { STYLE_BONUS, EFFECT_BONUS, DomainError, buildFrame, sortFrames, compareIds };
