class Action {
  constructor(kind, ident, item, oldValue) {
    this.kind = kind;
    this.ident = ident;
    this.item = item;
    this.oldValue = oldValue;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  recordAdd(item) {
    this.entries.push(new Action("ADD", item.ident, item.copy(), 0));
  }

  recordUpdate(ident, oldValue) {
    this.entries.push(new Action("UPDATE", ident, null, oldValue));
  }

  recordDelete(item) {
    this.entries.push(new Action("DEL", item.ident, item.copy(), 0));
  }

  empty() {
    return this.entries.length === 0;
  }

  undo(store) {
    if (this.entries.length === 0) {
      return null;
    }
    const action = this.entries.pop();
    if (action.kind === "ADD") {
      store.remove(action.ident);
    } else if (action.kind === "UPDATE") {
      store.update(action.ident, action.oldValue);
    } else {
      store.restore(action.item);
    }
    return action;
  }

  depth() {
    return this.entries.length;
  }
}

module.exports = { Action, History };
