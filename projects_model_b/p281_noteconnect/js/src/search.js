"use strict";

function filterNotes(registry, tag, minScore) {
  const selected = [];
  for (const note of registry.snapshotSource().values()) {
    if (tag !== "all" && note.tag !== tag) {
      continue;
    }
    if (note.score < minScore) {
      continue;
    }
    selected.push(note);
  }
  return selected;
}

function rankNotes(notes) {
  return notes.slice().sort((left, right) => {
    if (right.score !== left.score) {
      return right.score - left.score;
    }
    if (left.noteId < right.noteId) {
      return -1;
    }
    return left.noteId > right.noteId ? 1 : 0;
  });
}

function topNotes(notes, limit) {
  return rankNotes(notes).slice(0, limit);
}

function traverse(registry, start, depth) {
  const levels = new Map([[0, [start]]]);
  const visited = new Set([start]);
  let frontier = [start];
  let distance = 1;

  while (distance <= depth && frontier.length > 0) {
    const discovered = new Set();
    for (const current of frontier) {
      for (const neighbor of registry.neighbors(current)) {
        if (!visited.has(neighbor)) {
          discovered.add(neighbor);
        }
      }
    }
    if (discovered.size === 0) {
      break;
    }
    const ordered = Array.from(discovered).sort();
    for (const noteId of ordered) {
      visited.add(noteId);
    }
    levels.set(distance, ordered);
    frontier = ordered;
    distance += 1;
  }

  let edgeCount = 0;
  for (const noteId of visited) {
    for (const neighbor of registry.neighbors(noteId)) {
      if (visited.has(neighbor)) {
        edgeCount += 1;
      }
    }
  }
  edgeCount = Math.floor(edgeCount / 2);
  const orderedLevels = Array.from(levels.entries()).sort((left, right) => left[0] - right[0]);
  return { nodes: visited.size, edges: edgeCount, levels: orderedLevels };
}

module.exports = { filterNotes, rankNotes, topNotes, traverse };
