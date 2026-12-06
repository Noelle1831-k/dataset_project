"use strict";

const { STATUS_ACTIVE, STATUS_PENDING } = require("./store");

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  record_add_member(ident) {
    this.entries.push({ kind: "ADD_MEMBER", id: ident });
  }

  record_add_task(ident) {
    this.entries.push({ kind: "ADD_TASK", id: ident });
  }

  record_assign(task_id, member_id) {
    this.entries.push({ kind: "ASSIGN", task: task_id, member: member_id });
  }

  record_start(task_id, member_id, cost, day) {
    this.entries.push({ kind: "START", task: task_id, member: member_id, cost, day });
  }

  record_complete(task_id, member_id) {
    this.entries.push({ kind: "COMPLETE", task: task_id, member: member_id });
  }

  depth() {
    return this.entries.length;
  }

  undo(store) {
    if (this.entries.length === 0) {
      return "HISTORY";
    }
    const entry = this.entries.pop();
    if (entry.kind === "ADD_MEMBER") {
      store.drop_member(entry.id);
    } else if (entry.kind === "ADD_TASK") {
      store.drop_task(entry.id);
    } else if (entry.kind === "ASSIGN") {
      const task = store.tasks[entry.task];
      const member = store.members[entry.member];
      if (task !== undefined) {
        task.member = null;
      }
      if (member !== undefined) {
        member.busy = false;
        member.task = null;
      }
    } else if (entry.kind === "START") {
      const task = store.tasks[entry.task];
      if (task !== undefined) {
        task.status = STATUS_PENDING;
        task.cost = 0;
      }
      store.spent -= entry.cost;
      store.day -= entry.day;
    } else if (entry.kind === "COMPLETE") {
      const task = store.tasks[entry.task];
      const member = store.members[entry.member];
      if (task !== undefined) {
        task.status = STATUS_ACTIVE;
      }
      if (member !== undefined) {
        member.busy = true;
        member.task = entry.task;
        member.completed -= 1;
      }
    }
    return null;
  }
}

module.exports = { History };
