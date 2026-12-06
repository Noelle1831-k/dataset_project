"use strict";

function undirectedAdjacency(graph) {
  const ids = graph.nodeIds();
  const adj = {};
  for (let i = 0; i < ids.length; i += 1) {
    adj[ids[i]] = [];
  }
  const keys = graph.edgeKeys();
  for (let i = 0; i < keys.length; i += 1) {
    const edge = graph.edges[keys[i]];
    adj[edge.src].push(edge.dst);
    adj[edge.dst].push(edge.src);
  }
  for (let i = 0; i < ids.length; i += 1) {
    adj[ids[i]].sort();
  }
  return adj;
}

function componentCount(graph) {
  const adj = undirectedAdjacency(graph);
  const seen = {};
  let total = 0;
  const ids = graph.nodeIds();
  for (let i = 0; i < ids.length; i += 1) {
    const start = ids[i];
    if (seen[start] === true) {
      continue;
    }
    total += 1;
    const queue = [start];
    seen[start] = true;
    let head = 0;
    while (head < queue.length) {
      const cur = queue[head];
      head += 1;
      const bucket = adj[cur];
      for (let j = 0; j < bucket.length; j += 1) {
        if (seen[bucket[j]] !== true) {
          seen[bucket[j]] = true;
          queue.push(bucket[j]);
        }
      }
    }
  }
  return total;
}

function medianWeight(graph) {
  const ids = graph.nodeIds();
  const weights = [];
  for (let i = 0; i < ids.length; i += 1) {
    weights.push(graph.nodes[ids[i]].weight);
  }
  if (weights.length === 0) {
    return 0;
  }
  weights.sort(function (a, b) {
    return a - b;
  });
  const mid = Math.floor(weights.length / 2);
  if (weights.length % 2 === 1) {
    return weights[mid];
  }
  return Math.floor((weights[mid - 1] + weights[mid]) / 2);
}

function statsLine(graph) {
  const ids = graph.nodeIds();
  let totalWeight = 0;
  let isolated = 0;
  let maxIndeg = 0;
  for (let i = 0; i < ids.length; i += 1) {
    const nodeId = ids[i];
    totalWeight += graph.nodes[nodeId].weight;
    if (graph.degree(nodeId) === 0) {
      isolated += 1;
    }
    if (graph.indeg[nodeId] > maxIndeg) {
      maxIndeg = graph.indeg[nodeId];
    }
  }
  const n = ids.length;
  const mean = n === 0 ? 0 : Math.floor(totalWeight / n);
  const line = "STATS nodes=" + n + " edges=" + graph.edgeKeys().length
    + " total_weight=" + totalWeight + " mean=" + mean
    + " median=" + medianWeight(graph) + " components=" + componentCount(graph)
    + " isolated=" + isolated + " max_indegree=" + maxIndeg;
  return line;
}

module.exports = { undirectedAdjacency, componentCount, medianWeight, statsLine };
