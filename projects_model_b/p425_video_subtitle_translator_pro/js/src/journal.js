function createJournal() {
  const entries = [];

  function record(jobId, before, action) {
    const saved = before === null ? null : { ...before };
    entries.push({ jobId, before: saved, action });
  }

  function countFor(jobId) {
    let total = 0;
    for (const entry of entries) {
      if (entry.jobId === jobId) {
        total += 1;
      }
    }
    return total;
  }

  function take(jobId, steps) {
    const indexes = [];
    for (let index = 0; index < entries.length; index += 1) {
      if (entries[index].jobId === jobId) {
        indexes.push(index);
      }
    }
    if (indexes.length < steps) {
      return { ok: false, before: null };
    }
    const selected = indexes.slice(indexes.length - steps);
    const before = entries[selected[0]].before;
    for (let i = selected.length - 1; i >= 0; i -= 1) {
      entries.splice(selected[i], 1);
    }
    return { ok: true, before };
  }

  function actionsFor(jobId) {
    return entries.filter((entry) => entry.jobId === jobId).map((entry) => entry.action);
  }

  return { record, countFor, take, actionsFor, entries };
}

module.exports = { createJournal };
