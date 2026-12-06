"use strict";
// Undo stack: records the inverse of every successful mutation.

const { Article } = require("./store");

const MAX_FRAMES = 256;
const OP_ADD = "ADD";
const OP_DEL = "DEL";
const OP_UPD = "UPD";

class Frame {
  constructor(op, snapshot) {
    this.op = op;
    this.snapshot = snapshot;
  }
}

function record(frames, op, article) {
  const copy = article.clone();
  frames.push(new Frame(op, copy));
  const overflow = frames.length - MAX_FRAMES;
  if (overflow > 0) {
    frames.splice(0, overflow);
  }
}

function undoLast(store, frames) {
  if (frames.length === 0) {
    return null;
  }
  const frame = frames.pop();
  const article = frame.snapshot;
  if (frame.op === OP_ADD) {
    store.remove(article.ident);
  } else {
    const restored = new Article(article.ident, article.category,
      article.sentiment, article.views, article.title, article.createdAt);
    restored.reactions = article.reactions;
    store.insert(restored);
  }
  return frame;
}

module.exports = { MAX_FRAMES, OP_ADD, OP_DEL, OP_UPD, record, undoLast };
