class History {
  constructor() {
    this.stack = [];
  }

  record(kind, recordId, before, after) {
    this.stack.push({
      kind,
      id: recordId,
      before: before === null ? null : Object.assign({}, before),
      after: after === null ? null : Object.assign({}, after),
    });
  }

  pop() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack.pop();
  }

  depth() {
    return this.stack.length;
  }

  lastKind() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1].kind;
  }

  contains(recordId) {
    for (const snapshot of this.stack) {
      if (snapshot.id === recordId) {
        return true;
      }
    }
    return false;
  }

  replayKinds(limit) {
    const kinds = [];
    let index = this.stack.length - 1;
    while (index >= 0 && kinds.length < limit) {
      kinds.push(this.stack[index].kind);
      index -= 1;
    }
    return kinds;
  }
}

module.exports = { History };
