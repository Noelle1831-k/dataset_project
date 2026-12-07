const { cloneProfile } = require("./domain");
function createJournal() {
  const entries = [];
  function record(kind, pid, before = null) {
    if (entries.length >= 10000) entries.shift();
    entries.push({ kind, pid, before: cloneProfile(before) });
  }
  function depth() { return entries.length; }
  function pop() { return entries.length === 0 ? null : entries.pop(); }
  function peek() { return entries.length === 0 ? null : entries[entries.length - 1]; }
  function clear() { entries.length = 0; }
  return { record, depth, pop, peek, clear };
}
function replayEntry(entry, registry) {
  if (entry.before === null) {
    registry.remove(entry.pid);
  } else {
    registry.replace(cloneProfile(entry.before));
  }
}
module.exports = { createJournal, replayEntry };
