class ActionHistory {
  constructor() {
    this.actions = [];
  }

  clear() {
    this.actions.length = 0;
  }

  depth() {
    return this.actions.length;
  }

  record(kind, before) {
    const entry = {
      kind,
      id: before === null ? null : before.id,
      before,
    };
    this.actions.push(entry);
    return entry;
  }

  recordAdd(ident) {
    const entry = this.record("ADD", null);
    entry.id = ident;
  }

  recordChange(kind, before) {
    const entry = this.record(kind, before);
    if (before !== null) {
      entry.id = before.id;
    }
  }

  peek() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions[this.actions.length - 1];
  }

  undo() {
    if (this.actions.length === 0) {
      return null;
    }
    return this.actions.pop();
  }

  lastKind() {
    const entry = this.peek();
    if (entry === null) {
      return "";
    }
    return entry.kind;
  }
}

module.exports = { ActionHistory };
