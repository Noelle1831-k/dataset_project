"use strict";

function createRegistry() {
  const items = new Map();
  const order = [];
  return {
    add(challenge) {
      if (items.has(challenge.cid)) return false;
      items.set(challenge.cid, challenge);
      order.push(challenge.cid);
      return true;
    },
    get(cid) {
      return items.get(cid);
    },
    contains(cid) {
      return items.has(cid);
    },
    all() {
      return order.map((cid) => items.get(cid));
    },
    total() {
      return order.length;
    },
    countStatus(status) {
      let total = 0;
      for (const challenge of this.all()) {
        if (challenge.status === status) total += 1;
      }
      return total;
    },
    counts() {
      return { active: this.countStatus("active"), completed: this.countStatus("completed"),
        failed: this.countStatus("failed") };
    },
  };
}

module.exports = { createRegistry };
