const MAX_NOTES = 128;
const HISTORY_LIMIT = 32;

function makeState() {
  return { notes: new Map(), links: new Map(), history: [] };
}

function cloneNote(note) {
  return {
    id: note.id,
    title: note.title,
    template: note.template,
    color: note.color,
    font: note.font,
    priority: note.priority,
  };
}

function hasNote(state, noteId) {
  return state.notes.has(noteId);
}

function getNote(state, noteId) {
  return state.notes.get(noteId);
}

function addNoteRaw(state, note) {
  state.notes.set(note.id, cloneNote(note));
  if (!state.links.has(note.id)) {
    state.links.set(note.id, new Set());
  }
}

function removeNoteRaw(state, noteId) {
  const links = state.links.get(noteId);
  if (links !== undefined) {
    for (const other of Array.from(links)) {
      const otherLinks = state.links.get(other);
      if (otherLinks !== undefined) {
        otherLinks.delete(noteId);
      }
    }
  }
  state.links.delete(noteId);
  state.notes.delete(noteId);
}

function setLinkRaw(state, first, second, mode) {
  if (!state.links.has(first)) {
    state.links.set(first, new Set());
  }
  if (!state.links.has(second)) {
    state.links.set(second, new Set());
  }
  if (mode === 1) {
    state.links.get(first).add(second);
    state.links.get(second).add(first);
  } else {
    state.links.get(first).delete(second);
    state.links.get(second).delete(first);
  }
}

function areLinked(state, first, second) {
  const links = state.links.get(first);
  return links !== undefined && links.has(second);
}

function neighbors(state, noteId) {
  const links = state.links.get(noteId);
  if (links === undefined) {
    return [];
  }
  return Array.from(links).sort();
}

function degree(state, noteId) {
  const links = state.links.get(noteId);
  return links === undefined ? 0 : links.size;
}

function noteCount(state) {
  return state.notes.size;
}

function edgeCount(state) {
  let total = 0;
  for (const noteId of state.notes.keys()) {
    total += degree(state, noteId);
  }
  return Math.floor(total / 2);
}

function sortedIds(state) {
  return Array.from(state.notes.keys()).sort();
}

function allNotes(state) {
  return sortedIds(state).map((noteId) => state.notes.get(noteId));
}

module.exports = {
  MAX_NOTES, HISTORY_LIMIT, makeState, cloneNote, hasNote, getNote,
  addNoteRaw, removeNoteRaw, setLinkRaw, areLinked, neighbors, degree,
  noteCount, edgeCount, sortedIds, allNotes,
};
