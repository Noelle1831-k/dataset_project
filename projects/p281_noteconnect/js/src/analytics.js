"use strict";

function componentCount(store) {
  const seen = new Set();
  let components = 0;
  for (const note of store.allNotes()) {
    if (seen.has(note.id)) {
      continue;
    }
    components += 1;
    seen.add(note.id);
    const stack = [note.id];
    while (stack.length > 0) {
      const current = stack.pop();
      const node = store.find(current);
      if (node === undefined) {
        continue;
      }
      for (const neighbor of node.nbrs) {
        if (!seen.has(neighbor)) {
          seen.add(neighbor);
          stack.push(neighbor);
        }
      }
    }
  }
  return components;
}

function truncatedMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  if (total >= 0) {
    return Math.floor(total / count);
  }
  return -Math.floor((-total) / count);
}

function densityPpm(noteCount, linkCount) {
  if (noteCount < 2) {
    return 0;
  }
  const numerator = 2000000 * linkCount;
  const denominator = noteCount * (noteCount - 1);
  return Math.floor(numerator / denominator);
}

function statsLine(store) {
  const notes = store.allNotes();
  const noteCount = notes.length;
  let totalScore = 0;
  let maxDegree = 0;
  let isolated = 0;
  for (const note of notes) {
    totalScore += note.score;
    const degree = note.nbrs.length;
    if (degree > maxDegree) {
      maxDegree = degree;
    }
    if (degree === 0) {
      isolated += 1;
    }
  }
  const average = truncatedMean(totalScore, noteCount);
  const components = componentCount(store);
  const density = densityPpm(noteCount, store.linkCount);
  return `STATS ${noteCount} ${store.linkCount} ${components} ${average} ${maxDegree} ${isolated} ${density}`;
}

module.exports = { componentCount, truncatedMean, densityPpm, statsLine };
