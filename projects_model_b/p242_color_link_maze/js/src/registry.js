"use strict";

function createRegistry() {
  let width = 0;
  let height = 0;
  let blocks = [];
  let links = [];

  function reset(w, h) {
    width = w;
    height = h;
    blocks = [];
    links = [];
  }

  function occupied(row, col) {
    return blocks.some((block) => block.row === row && block.col === col);
  }

  function find(id) {
    return blocks.find((block) => block.id === id);
  }

  function hasLink(a, b) {
    return links.some((link) => link.a === a && link.b === b);
  }

  function addBlock(block) {
    blocks.push(block);
  }

  function addLink(link) {
    links.push(link);
  }

  function colorCounts() {
    const counts = {};
    blocks.forEach((block) => {
      counts[block.color] = (counts[block.color] || 0) + 1;
    });
    return counts;
  }

  function components() {
    const adjacency = {};
    blocks.forEach((block) => { adjacency[block.id] = []; });
    links.forEach((link) => {
      if (adjacency[link.a]) adjacency[link.a].push(link.b);
      if (adjacency[link.b]) adjacency[link.b].push(link.a);
    });
    const seen = new Set();
    const groups = [];
    const ids = Object.keys(adjacency).map(Number).sort((a, b) => a - b);
    ids.forEach((id) => {
      if (seen.has(id)) return;
      const stack = [id];
      const members = [];
      seen.add(id);
      while (stack.length > 0) {
        const current = stack.pop();
        members.push(current);
        const next = adjacency[current].slice().sort((a, b) => a - b);
        next.forEach((other) => {
          if (!seen.has(other)) {
            seen.add(other);
            stack.push(other);
          }
        });
      }
      groups.push({ color: find(id).color, members: members });
    });
    return groups;
  }

  function degrees() {
    const result = {};
    blocks.forEach((block) => { result[block.id] = 0; });
    links.forEach((link) => {
      if (result[link.a] !== undefined) result[link.a] += 1;
      if (result[link.b] !== undefined) result[link.b] += 1;
    });
    return result;
  }

  function snapshot() {
    return { width: width, height: height,
      blocks: blocks.map((block) => ({ ...block })),
      links: links.map((link) => ({ ...link })) };
  }

  function restore(snap) {
    width = snap.width;
    height = snap.height;
    blocks = snap.blocks.map((block) => ({ ...block }));
    links = snap.links.map((link) => ({ ...link }));
  }

  return { reset, occupied, find, hasLink, addBlock, addLink, colorCounts,
    components, degrees, snapshot, restore,
    getWidth: () => width, getHeight: () => height,
    getBlocks: () => blocks, getLinks: () => links };
}

module.exports = { createRegistry };
