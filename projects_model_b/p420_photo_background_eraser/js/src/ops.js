"use strict";

const { LexError } = require("./lexer");
const {
  REPLACE_MIN_BP,
  DomainError,
  coverageBp,
  createImage,
  validRect,
} = require("./domain");
const { record, rewind } = require("./journal");

function repaint(image, entry) {
  if (entry.kind === "REPLACE") {
    image.bg = entry.bg;
    return;
  }
  const value = entry.kind === "ERASE" ? 1 : 0;
  for (let row = entry.y; row < entry.y + entry.h; row += 1) {
    for (let col = entry.x; col < entry.x + entry.w; col += 1) {
      image.mask[row * image.width + col] = value;
    }
  }
}

function createOperations(registry) {
  function lookup(imageId) {
    const image = registry.find(imageId);
    if (image === undefined) {
      throw new LexError("NOT_FOUND");
    }
    return image;
  }

  function checkRect(image, x, y, w, h) {
    if (!validRect(image, x, y, w, h)) {
      throw new LexError("OUT_OF_BOUNDS");
    }
  }

  function create(imageId, width, height, bg) {
    let image;
    try {
      image = createImage(imageId, width, height, bg);
    } catch (error) {
      if (error instanceof DomainError) {
        throw new LexError(error.code);
      }
      throw error;
    }
    if (!registry.add(image)) {
      throw new LexError("DUPLICATE_ID");
    }
    return image;
  }

  function erase(imageId, x, y, w, h) {
    const image = lookup(imageId);
    checkRect(image, x, y, w, h);
    let added = 0;
    for (let row = y; row < y + h; row += 1) {
      for (let col = x; col < x + w; col += 1) {
        const index = row * image.width + col;
        if (image.mask[index] === 0) {
          image.mask[index] = 1;
          added += 1;
        }
      }
    }
    record(image, { kind: "ERASE", x, y, w, h, bg: 0 });
    return { image, added };
  }

  function restore(imageId, x, y, w, h) {
    const image = lookup(imageId);
    checkRect(image, x, y, w, h);
    let removed = 0;
    for (let row = y; row < y + h; row += 1) {
      for (let col = x; col < x + w; col += 1) {
        const index = row * image.width + col;
        if (image.mask[index] === 1) {
          image.mask[index] = 0;
          removed += 1;
        }
      }
    }
    record(image, { kind: "RESTORE", x, y, w, h, bg: 0 });
    return { image, removed };
  }

  function replace(imageId, bg) {
    const image = lookup(imageId);
    if (coverageBp(image) < REPLACE_MIN_BP) {
      throw new LexError("LOW_COVERAGE");
    }
    image.bg = bg;
    record(image, { kind: "REPLACE", x: 0, y: 0, w: 0, h: 0, bg });
    return image;
  }

  function rollback(imageId, steps) {
    const image = lookup(imageId);
    if (steps < 1 || steps > image.journal.length) {
      throw new LexError("ROLLBACK_RANGE");
    }
    return { image, revisions: rewind(image, steps, repaint) };
  }

  return { lookup, create, erase, restore, replace, rollback };
}

module.exports = { createOperations };
