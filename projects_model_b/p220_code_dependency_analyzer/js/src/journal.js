// Mutation history log with snapshot capture and rollback replay.
"use strict";

const { createNode } = require("./domain");

const MAX_HISTORY = 4096;

function createSnapshot(label) {
  return { label, nodes: new Map(), edges: [] };
}

function createJournal(limit) {
  const cap = typeof limit === "number" ? limit : MAX_HISTORY;
  const frames = [];
  let applied = 0;

  function depth() {
    return frames.length;
  }

  function capture(registry, label) {
    const snap = createSnapshot(label);
    registry.nodes.forEach((node, name) => {
      snap.nodes.set(name, node.loc);
    });
    registry.edgeList.forEach((edge) => {
      snap.edges.push([edge[0], edge[1]]);
    });
    return snap;
  }

  function push(snap) {
    if (frames.length >= cap) {
      frames.shift();
    }
    frames.push(snap);
    return snap;
  }

  function restore(registry, snap) {
    registry.reset();
    const names = Array.from(snap.nodes.keys()).sort();
    for (let i = 0; i < names.length; i += 1) {
      registry.nodes.set(names[i], createNode(names[i], snap.nodes.get(names[i])));
    }
    for (let i = 0; i < snap.edges.length; i += 1) {
      const edge = snap.edges[i];
      const src = registry.nodes.get(edge[0]);
      const dst = registry.nodes.get(edge[1]);
      if (src === undefined || dst === undefined) {
        continue;
      }
      src.outEdges.add(edge[1]);
      dst.inEdges.add(edge[0]);
      registry.edgeKeys.add(edge[0] + "\u0000" + edge[1]);
      registry.edgeList.push([edge[0], edge[1]]);
    }
  }

  function rollback(registry, steps) {
    let done = 0;
    while (done < steps && frames.length > 0) {
      const snap = frames.pop();
      restore(registry, snap);
      done += 1;
    }
    applied += done;
    return done;
  }

  function lastLabel() {
    return frames.length === 0 ? "-" : frames[frames.length - 1].label;
  }

  function clear() {
    frames.length = 0;
  }

  function appliedCount() {
    return applied;
  }

  return { frames, depth, capture, push, restore, rollback, lastLabel, clear, appliedCount };
}

module.exports = { createJournal, createSnapshot, MAX_HISTORY };
