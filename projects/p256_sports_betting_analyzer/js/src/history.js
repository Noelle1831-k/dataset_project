class History {
  constructor(capacity = 64) {
    this.capacity = capacity;
    this.entries = [];
  }

  push(label, snapshot) {
    if (this.entries.length >= this.capacity) {
      this.entries.shift();
    }
    this.entries.push({ label, snapshot });
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  depth() {
    return this.entries.length;
  }

  peek() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries[this.entries.length - 1];
  }

  resize(capacity) {
    this.capacity = Math.max(1, capacity);
    while (this.entries.length > this.capacity) {
      this.entries.shift();
    }
  }

  clear() {
    this.entries = [];
  }
}

module.exports = { History };
