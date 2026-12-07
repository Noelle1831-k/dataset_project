// Bounded undo stack of full game snapshots with inverse replay.
const MAX_DEPTH = 256;

class History {
  constructor() {
    this.frames = [];
  }

  push(game) {
    this.frames.push(game.snapshot());
    if (this.frames.length > MAX_DEPTH) {
      this.frames.shift();
    }
    return this.frames.length;
  }

  pop() {
    if (this.frames.length === 0) {
      return undefined;
    }
    return this.frames.pop();
  }

  clear() {
    this.frames = [];
  }

  depth() {
    return this.frames.length;
  }

  undo(game) {
    const frame = this.pop();
    if (frame === undefined) {
      return -1;
    }
    game.restore(frame);
    return this.frames.length;
  }
}

function undoCommand(game, hist) {
  const remaining = hist.undo(game);
  if (remaining < 0) {
    return { game, line: "ERR EMPTY" };
  }
  return { game, line: "OK UNDO " + remaining };
}

module.exports = { MAX_DEPTH, History, undoCommand };
