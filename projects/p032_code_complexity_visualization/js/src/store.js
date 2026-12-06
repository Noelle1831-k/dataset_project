"use strict";

function newState() {
  return { items: Object.create(null), children: Object.create(null), undo: [] };
}

function createItem(state, id, parent, name, loc, cc, dup) {
  const item = { id, parent, name, loc, cc, dup };
  state.items[id] = item;
  if (!state.children[parent]) {
    state.children[parent] = [];
  }
  state.children[parent].push(id);
  if (!state.children[id]) {
    state.children[id] = [];
  }
  return item;
}

function getItem(state, id) {
  const item = state.items[id];
  return item === undefined ? null : item;
}

function deleteItem(state, id) {
  const item = state.items[id];
  const siblings = state.children[item.parent];
  const at = siblings.indexOf(id);
  if (at >= 0) {
    siblings.splice(at, 1);
  }
  delete state.children[id];
  delete state.items[id];
  return item;
}

function childrenOf(state, id) {
  const list = state.children[id];
  return list ? list.slice() : [];
}

function hasChildren(state, id) {
  const list = state.children[id];
  return list !== undefined && list.length > 0;
}

function depthOf(state, id) {
  let depth = 1;
  let cursor = getItem(state, id);
  let seen = 0;
  while (cursor !== null && cursor.parent !== 0 && seen <= Object.keys(state.items).length) {
    cursor = getItem(state, cursor.parent);
    depth += 1;
    seen += 1;
  }
  return depth;
}

function snapshot(state) {
  const items = Object.create(null);
  const children = Object.create(null);
  for (const key of Object.keys(state.items)) {
    items[key] = Object.assign({}, state.items[key]);
  }
  for (const key of Object.keys(state.children)) {
    children[key] = state.children[key].slice();
  }
  return { items, children };
}

function restore(state, snap) {
  state.items = Object.create(null);
  state.children = Object.create(null);
  for (const key of Object.keys(snap.items)) {
    state.items[key] = Object.assign({}, snap.items[key]);
  }
  for (const key of Object.keys(snap.children)) {
    state.children[key] = snap.children[key].slice();
  }
}

module.exports = {
  newState, createItem, getItem, deleteItem, childrenOf, hasChildren,
  depthOf, snapshot, restore
};
