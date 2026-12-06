"use strict";

const STATUS_PENDING = "PENDING";
const STATUS_ACTIVE = "ACTIVE";
const STATUS_DONE = "DONE";

class Member {
  constructor(ident, skill, rate) {
    this.ident = ident;
    this.skill = skill;
    this.rate = rate;
    this.busy = false;
    this.task = null;
    this.completed = 0;
  }
}

class Task {
  constructor(ident, skill, duration, priority, dep) {
    this.ident = ident;
    this.skill = skill;
    this.duration = duration;
    this.priority = priority;
    this.dep = dep;
    this.status = STATUS_PENDING;
    this.member = null;
    this.cost = 0;
  }
}

class Store {
  constructor() {
    this.reset(0);
  }

  reset(budget) {
    this.budget = budget;
    this.spent = 0;
    this.day = 0;
    this.members = {};
    this.member_order = [];
    this.tasks = {};
    this.task_order = [];
  }

  remaining() {
    return this.budget - this.spent;
  }

  add_member(member) {
    this.members[member.ident] = member;
    this.member_order.push(member.ident);
  }

  add_task(task) {
    this.tasks[task.ident] = task;
    this.task_order.push(task.ident);
  }

  drop_member(ident) {
    delete this.members[ident];
    const index = this.member_order.indexOf(ident);
    if (index >= 0) {
      this.member_order.splice(index, 1);
    }
  }

  drop_task(ident) {
    delete this.tasks[ident];
    const index = this.task_order.indexOf(ident);
    if (index >= 0) {
      this.task_order.splice(index, 1);
    }
  }

  dep_done(task) {
    if (task.dep === null) {
      return true;
    }
    const parent = this.tasks[task.dep];
    return parent !== undefined && parent.status === STATUS_DONE;
  }

  counts() {
    let total = this.task_order.length;
    let done = 0;
    let active = 0;
    let pending = 0;
    let blocked = 0;
    for (const ident of this.task_order) {
      const task = this.tasks[ident];
      if (task.status === STATUS_DONE) {
        done += 1;
      } else if (task.status === STATUS_ACTIVE) {
        active += 1;
      } else {
        pending += 1;
        if (!this.dep_done(task)) {
          blocked += 1;
        }
      }
    }
    return [total, done, active, pending, blocked];
  }
}

module.exports = { Member, Task, Store, STATUS_PENDING, STATUS_ACTIVE, STATUS_DONE };
