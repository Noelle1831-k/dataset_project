"use strict";

const analytics = require("./analytics");
const ranking = require("./ranking");

function noteLines(store, id) {
  const note = store.find(id);
  if (note === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const lines = [`NOTE ${note.id} ${note.title} ${note.tag} ${note.score} ${note.nbrs.length}`];
  if (note.nbrs.length > 0) {
    lines.push(`NBRS ${note.nbrs.length} ${note.nbrs.join(" ")}`);
  } else {
    lines.push("NBRS 0");
  }
  return lines;
}

function listTag(store, tag) {
  let notes = store.allNotes().filter((note) => tag === "*" || note.tag === tag);
  notes = ranking.sortNotes(notes);
  const lines = [`LIST ${notes.length}`];
  for (const note of notes) {
    lines.push(`ITEM ${note.id} ${note.title} ${note.tag} ${note.score} ${note.nbrs.length}`);
  }
  return lines;
}

function topNotes(store, limit) {
  const notes = ranking.topK(store.allNotes(), limit);
  const lines = [`RANK ${notes.length}`];
  for (const note of notes) {
    lines.push(`ITEM ${note.id} ${note.title} ${note.tag} ${note.score} ${note.nbrs.length}`);
  }
  return lines;
}

function pathLines(store, first, second) {
  if (store.find(first) === undefined || store.find(second) === undefined) {
    return ["ERR NOT_FOUND"];
  }
  if (first === second) {
    return [`PATH 0 1 ${first}`];
  }
  const previous = new Map([[first, 0]]);
  const queue = [first];
  let head = 0;
  let found = false;
  while (head < queue.length && !found) {
    const current = queue[head];
    head += 1;
    const node = store.find(current);
    if (node === undefined) {
      continue;
    }
    for (const neighbor of node.nbrs) {
      if (previous.has(neighbor)) {
        continue;
      }
      previous.set(neighbor, current);
      if (neighbor === second) {
        found = true;
        break;
      }
      queue.push(neighbor);
    }
  }
  if (!found) {
    return ["PATH -1 0"];
  }
  const route = [];
  let cursor = second;
  while (cursor !== 0) {
    route.push(cursor);
    if (cursor === first) {
      break;
    }
    cursor = previous.get(cursor);
  }
  route.reverse();
  return [`PATH ${route.length - 1} ${route.length} ${route.join(" ")}`];
}

function suggestLines(store, id, limit) {
  const origin = store.find(id);
  if (origin === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const originNeighbors = new Set(origin.nbrs);
  const candidates = [];
  for (const note of store.allNotes()) {
    if (note.id === id || originNeighbors.has(note.id)) {
      continue;
    }
    let shared = 0;
    for (const neighbor of note.nbrs) {
      if (originNeighbors.has(neighbor)) {
        shared += 1;
      }
    }
    const affinity = shared * 3 + (note.tag === origin.tag ? 5 : 0);
    candidates.push({ affinity, note });
  }
  candidates.sort((one, two) => two.affinity - one.affinity || one.note.id - two.note.id);
  const chosen = candidates.slice(0, limit);
  const lines = [`SUGGEST ${chosen.length}`];
  for (const candidate of chosen) {
    const note = candidate.note;
    lines.push(`SUGGEST-ITEM ${note.id} ${note.title} ${note.tag} ${note.score} ${note.nbrs.length} ${candidate.affinity}`);
  }
  return lines;
}

function statsLines(store) {
  return [analytics.statsLine(store)];
}

module.exports = { noteLines, listTag, topNotes, pathLines, suggestLines, statsLines };
