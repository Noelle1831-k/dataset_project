"use strict";

const parser = require("./parser");

function createNode(graph, history, args) {
  if (args.length !== 4) {
    return ["ERR BAD_ARG"];
  }
  const nodeId = args[0];
  const title = args[1];
  const color = args[2];
  if (!parser.validId(nodeId) || !parser.validTitle(title) || !parser.validColor(color)) {
    return ["ERR BAD_ARG"];
  }
  const weight = parser.clampInt(args[3], 0, 1000);
  if (weight === null) {
    return ["ERR BAD_ARG"];
  }
  if (graph.hasNode(nodeId)) {
    return ["ERR DUP_ID"];
  }
  graph.addNode(nodeId, title, color, weight);
  history.record({ kind: "add_node", id: nodeId });
  const lines = ["OK NODE " + nodeId];
  lines.push("NODE " + nodeId + " " + title + " " + color + " " + weight);
  return lines;
}

function createEdge(graph, history, args) {
  if (args.length !== 4) {
    return ["ERR BAD_ARG"];
  }
  const src = args[0];
  const dst = args[1];
  const label = args[2];
  if (!parser.validId(src) || !parser.validId(dst) || !parser.validLabel(label)) {
    return ["ERR BAD_ARG"];
  }
  const weight = parser.clampInt(args[3], 1, 1000);
  if (weight === null) {
    return ["ERR BAD_ARG"];
  }
  if (src === dst) {
    return ["ERR SELF_EDGE"];
  }
  if (!graph.hasNode(src) || !graph.hasNode(dst)) {
    return ["ERR NO_NODE"];
  }
  if (graph.hasEdge(src, dst)) {
    return ["ERR DUP_EDGE"];
  }
  graph.addEdge(src, dst, label, weight);
  history.record({ kind: "add_edge", src: src, dst: dst });
  const lines = ["OK EDGE " + src + " " + dst];
  lines.push("EDGE " + src + " " + dst + " " + label + " " + weight);
  return lines;
}

function deleteNode(graph, history, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const nodeId = args[0];
  if (!parser.validId(nodeId)) {
    return ["ERR BAD_ARG"];
  }
  if (!graph.hasNode(nodeId)) {
    return ["ERR NO_NODE"];
  }
  const node = graph.nodes[nodeId];
  const removedKeys = graph.incidentEdges(nodeId);
  const saved = [];
  for (let i = 0; i < removedKeys.length; i += 1) {
    const edge = graph.edges[removedKeys[i]];
    saved.push({ src: edge.src, dst: edge.dst, label: edge.label, weight: edge.weight });
    graph.removeEdge(edge.src, edge.dst);
  }
  delete graph.nodes[nodeId];
  delete graph.out[nodeId];
  delete graph.indeg[nodeId];
  history.record({ kind: "del_node", id: nodeId, node: node, edges: saved });
  return ["OK DELNODE " + nodeId + " " + saved.length];
}

function deleteEdge(graph, history, args) {
  if (args.length !== 2) {
    return ["ERR BAD_ARG"];
  }
  const src = args[0];
  const dst = args[1];
  if (!parser.validId(src) || !parser.validId(dst)) {
    return ["ERR BAD_ARG"];
  }
  if (!graph.hasEdge(src, dst)) {
    return ["ERR NO_EDGE"];
  }
  const edge = graph.edges[src + "\u0001" + dst];
  graph.removeEdge(src, dst);
  history.record({ kind: "del_edge", src: src, dst: dst, label: edge.label, weight: edge.weight });
  return ["OK DELEDGE " + src + " " + dst];
}

module.exports = { createNode, createEdge, deleteNode, deleteEdge };
