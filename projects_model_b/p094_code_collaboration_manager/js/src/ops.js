"use strict";

const { lexError } = require("./lexer");
const {
  STATUS_MERGED,
  applyConflict,
  applyReview,
  buildWorkspace,
  mergeable,
} = require("./domain");

function createOperations(registry, journal) {
  function lookup(eid) {
    if (!registry.has(eid)) {
      throw lexError("NOTFOUND");
    }
    return registry.get(eid);
  }

  function create(eid, owner, lines, priority) {
    if (registry.has(eid)) {
      throw lexError("DUP");
    }
    const workspace = buildWorkspace(eid, owner, lines, priority);
    journal.push("CREATE", eid, null);
    registry.add(workspace);
    return workspace;
  }

  function review(eid, amount) {
    const workspace = lookup(eid);
    const updated = applyReview(workspace, amount);
    journal.push("REVIEW", eid, Object.assign({}, workspace));
    registry.put(updated);
    return updated;
  }

  function conflict(eid, delta) {
    const workspace = lookup(eid);
    const updated = applyConflict(workspace, delta);
    journal.push("CONFLICT", eid, Object.assign({}, workspace));
    registry.put(updated);
    return updated;
  }

  function merge(eid) {
    const workspace = lookup(eid);
    if (workspace.status === STATUS_MERGED) {
      throw lexError("STATUS");
    }
    if (workspace.lines === 0) {
      throw lexError("EMPTY");
    }
    if (!mergeable(workspace)) {
      throw lexError("POLICY");
    }
    const updated = Object.assign({}, workspace, {
      status: STATUS_MERGED,
      rev: workspace.rev + 1,
    });
    journal.push("MERGE", eid, Object.assign({}, workspace));
    registry.put(updated);
    return updated;
  }

  function rollback(steps) {
    if (steps < 1 || steps > journal.size()) {
      throw lexError("RANGE");
    }
    let restored = 0;
    for (let index = 0; index < steps; index += 1) {
      const entry = journal.pop();
      if (entry === null) {
        break;
      }
      if (entry.prev === null) {
        registry.remove(entry.eid);
      } else {
        registry.put(entry.prev);
      }
      restored += 1;
    }
    return restored;
  }

  return { registry, journal, lookup, create, review, conflict, merge, rollback };
}

module.exports = { createOperations };
