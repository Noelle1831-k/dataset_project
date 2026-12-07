class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  is_empty() {
    return this.stack.length === 0;
  }

  lastCommand() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1].name;
  }

  push(name, snap) {
    this.stack.push({ name, snap });
    if (this.stack.length > 4096) {
      this.stack.shift();
    }
  }

  undo(world) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    world.restore(entry.snap);
    return entry.name;
  }
}

module.exports = { History };
