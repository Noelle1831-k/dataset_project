"use strict";

function precedes(graph, left, right) {
  const li = graph.indeg[left];
  const ri = graph.indeg[right];
  if (li !== ri) {
    return li > ri ? -1 : 1;
  }
  const lw = graph.nodes[left].weight;
  const rw = graph.nodes[right].weight;
  if (lw !== rw) {
    return lw > rw ? -1 : 1;
  }
  if (left === right) {
    return 0;
  }
  return left < right ? -1 : 1;
}

function orderNodes(graph) {
  return graph.nodeIds().sort(function (a, b) {
    return precedes(graph, a, b);
  });
}

function topNodes(graph, k) {
  if (k <= 0) {
    return ["ERR BAD_K"];
  }
  const ordered = orderNodes(graph);
  if (ordered.length === 0) {
    return ["EMPTY"];
  }
  const limit = k < ordered.length ? k : ordered.length;
  const lines = [];
  for (let pos = 0; pos < limit; pos += 1) {
    const nodeId = ordered[pos];
    lines.push("RANK " + (pos + 1) + " " + nodeId + " " + graph.indeg[nodeId] + " " + graph.nodes[nodeId].weight);
  }
  return lines;
}

module.exports = { precedes, orderNodes, topNodes };
