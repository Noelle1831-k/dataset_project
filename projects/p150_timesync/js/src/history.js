"use strict";

// Undo stack storing inverse actions for every state transition.

const OP_DELETE = 0;
const OP_RESTORE = 1;

class History {
  constructor() {
    this.records = [];
    this.undoCount = 0;
  }

  clear() {
    this.records = [];
    this.undoCount = 0;
  }

  depth() {
    return this.records.length;
  }

  canUndo() {
    return this.records.length > 0;
  }

  recordAdd(tid) {
    this.records.push({ op: OP_DELETE, tid, task: null });
  }

  recordUpdate(oldTask) {
    this.records.push({ op: OP_RESTORE, tid: oldTask.tid, task: oldTask });
  }

  recordDelete(task) {
    this.records.push({ op: OP_RESTORE, tid: task.tid, task });
  }

  undo(st) {
    if (this.records.length === 0) {
      return false;
    }
    const record = this.records.pop();
    if (record.op === OP_DELETE) {
      if (st.exists(record.tid)) {
        st.remove(record.tid);
      }
    } else if (record.task !== null) {
      st.insert(record.task);
    }
    this.undoCount += 1;
    return true;
  }
}

module.exports = { OP_DELETE, OP_RESTORE, History };
