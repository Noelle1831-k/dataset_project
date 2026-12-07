const MAX_HISTORY = 20;

class History {
  constructor() {
    this.items = [];
  }

  pushState(state) {
    this.items.push(state);
    if (this.items.length > MAX_HISTORY) {
      this.items.shift();
    }
  }

  undo(farm) {
    if (this.items.length === 0) {
      return false;
    }
    const state = this.items.pop();
    farm.restore(state);
    return true;
  }

  depth() {
    return this.items.length;
  }

  clear() {
    this.items = [];
  }

  label(index) {
    if (index < 0 || index >= this.items.length) {
      return "NONE";
    }
    return `SNAP${index + 1}`;
  }
}

function record(before, after) {
  if (JSON.stringify(before) === JSON.stringify(after)) {
    return 0;
  }
  return 1;
}

module.exports = { MAX_HISTORY, History, record };
