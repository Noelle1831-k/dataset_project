"use strict";

const { Node } = require("./store");
const { HIST_ADD, HIST_DEL, HIST_DEP, HIST_UNDEP } = require("./history");

const M_OK = 0;
const M_DUP = 1;
const M_NOTFOUND = 2;
const M_NOEDGE = 3;
const M_FULL = 4;
const M_SELF = 5;

function insertNode(store, history, nid, name, kind, loc) {
  if (store.hasNode(nid)) {
    return M_DUP;
  }
  const node = new Node(nid, name, kind, loc);
  if (!store.addNode(node)) {
    return M_FULL;
  }
  history.record(HIST_ADD, [nid]);
  return M_OK;
}

function linkNodes(store, history, src, dst) {
  if (src === dst) {
    return M_SELF;
  }
  if (!store.hasNode(src) || !store.hasNode(dst)) {
    return M_NOTFOUND;
  }
  if (store.hasEdge(src, dst)) {
    return M_DUP;
  }
  if (!store.addEdge(src, dst)) {
    return M_FULL;
  }
  history.record(HIST_DEP, [src, dst]);
  return M_OK;
}

function unlinkNodes(store, history, src, dst) {
  if (src === dst) {
    return M_SELF;
  }
  if (!store.hasNode(src) || !store.hasNode(dst)) {
    return M_NOTFOUND;
  }
  if (!store.dropEdge(src, dst)) {
    return M_NOEDGE;
  }
  history.record(HIST_UNDEP, [src, dst]);
  return M_OK;
}

function deleteNode(store, history, nid) {
  const node = store.get(nid);
  if (node === null) {
    return [M_NOTFOUND, 0];
  }
  const incident = [];
  for (const edge of store.edges) {
    if (edge[0] === nid || edge[1] === nid) {
      incident.push([edge[0], edge[1]]);
    }
  }
  const removed = store.dropIncident(nid);
  store.dropNode(nid);
  history.record(HIST_DEL, [[nid, node.name, node.kind, node.loc], incident]);
  return [M_OK, removed];
}

module.exports = {
  M_OK,
  M_DUP,
  M_NOTFOUND,
  M_NOEDGE,
  M_FULL,
  M_SELF,
  insertNode,
  linkNodes,
  unlinkNodes,
  deleteNode,
};
