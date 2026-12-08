"use strict";

const { cloneTask, overlaps, slotEnd } = require("./domain");

function failure(code) { return { ok: false, lines: [`ERR ${code}`] }; }
function success(line) { return { ok: true, lines: [line] }; }

function createOperations(registry, journal) {
  function findSlot(task, ignoreId = null) {
    const busy = registry.activeTasks()
      .filter((other) => other.id !== ignoreId && other.slot_start >= 0)
      .filter((other) => overlaps(task.window_start, task.window_end,
        other.slot_start, other.slot_start + other.duration))
      .map((other) => [other.slot_start, other.slot_start + other.duration])
      .sort((a, b) => a[0] - b[0]);
    let cursor = task.window_start;
    const limit = task.window_end - task.duration;
    for (const [start, end] of busy) {
      if (end <= cursor) continue;
      if (start > cursor && cursor <= limit && cursor + task.duration <= start) return cursor;
      if (end > cursor) cursor = end;
    }
    return cursor <= limit ? cursor : null;
  }

  return {
    findSlot,
    register(task) {
      if (registry.has(task.id)) return failure("E_DUP");
      const slot = findSlot(task);
      if (slot === null) return failure("E_FULL");
      const before = registry.snapshot();
      task.slot_start = slot;
      registry.add(task);
      journal.record(before);
      return success(`OK REGISTER id=${task.id} slot=${task.slot_start}-${slotEnd(task)} status=${task.status}`);
    },
    update(id, changes) {
      const old = registry.get(id);
      if (old === undefined) return failure("E_NOTFOUND");
      const candidate = cloneTask(old);
      if ("title" in changes) candidate.title = changes.title;
      if ("priority" in changes) candidate.priority = changes.priority;
      if ("duration" in changes) candidate.duration = changes.duration;
      if ("window" in changes) [candidate.window_start, candidate.window_end] = changes.window;
      if ("category" in changes) candidate.category = changes.category;
      if ("status" in changes) candidate.status = changes.status;
      if (candidate.duration > candidate.window_end - candidate.window_start) return failure("E_VALUE");
      if ("duration" in changes || "window" in changes || "status" in changes) {
        const slot = findSlot(candidate, id);
        if (slot === null) return failure("E_FULL");
        candidate.slot_start = slot;
      }
      const before = registry.snapshot();
      registry.replace(candidate);
      journal.record(before);
      return success(`OK UPDATE id=${id} slot=${candidate.slot_start}-${slotEnd(candidate)} status=${candidate.status}`);
    },
    remove(id) {
      if (!registry.has(id)) return failure("E_NOTFOUND");
      const before = registry.snapshot();
      registry.remove(id);
      journal.record(before);
      return success(`OK REMOVE id=${id} remaining=${registry.size()}`);
    },
  };
}

module.exports = { createOperations };
