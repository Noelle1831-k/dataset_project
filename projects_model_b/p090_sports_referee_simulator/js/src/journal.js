// Append-only decision history with a parallel rollback snapshot stack.
function createJournal() {
  let entries = [];
  let stack = [];
  let seq = 0;

  function record(kind, team, match, weight) {
    seq += 1;
    const entry = {
      seq,
      kind,
      team: team === undefined ? null : team,
      mode: match === null || match === undefined ? null : match.mode,
      tick: match === null || match === undefined ? 0 : match.tick,
      weight,
    };
    entries.push(entry);
    return entry;
  }

  function push(snapshot, kind) {
    stack.push({ kind, snap: snapshot });
    return stack.length;
  }

  function pop() {
    if (stack.length === 0) {
      return null;
    }
    const frame = stack.pop();
    return frame.snap;
  }

  function depth() {
    return stack.length;
  }

  function all() {
    return entries.slice();
  }

  function size() {
    return entries.length;
  }

  function byKind(kind) {
    return entries.filter((entry) => entry.kind === kind);
  }

  function last() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1];
  }

  function reset() {
    entries = [];
    stack = [];
    seq = 0;
  }

  return { record, push, pop, depth, entries: all, size, byKind, last, reset };
}

module.exports = { createJournal };
