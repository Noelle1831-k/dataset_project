"use strict";

const MAX_FOLDERS = 512;
const MAX_HISTORY = 64;
const MAX_DEPTH = 1024;

function newState() {
  return { folders: [], history: [] };
}

function findFolder(state, fid) {
  for (const folder of state.folders) {
    if (folder.id === fid) {
      return folder;
    }
  }
  return null;
}

function folderPath(state, folder) {
  const parts = [folder.name];
  let parent = folder.parent;
  let steps = 0;
  while (parent !== 0 && steps <= MAX_DEPTH) {
    const holder = findFolder(state, parent);
    if (holder === null) {
      break;
    }
    parts.push(holder.name);
    parent = holder.parent;
    steps += 1;
  }
  parts.reverse();
  return "/" + parts.join("/");
}

function folderDepth(state, folder) {
  let depth = 1;
  let parent = folder.parent;
  let steps = 0;
  while (parent !== 0 && steps <= MAX_DEPTH) {
    const holder = findFolder(state, parent);
    if (holder === null) {
      break;
    }
    depth += 1;
    parent = holder.parent;
    steps += 1;
  }
  return depth;
}

function pathExists(state, path) {
  for (const folder of state.folders) {
    if (folderPath(state, folder) === path) {
      return folder;
    }
  }
  return null;
}

function childCount(state, fid) {
  let total = 0;
  for (const folder of state.folders) {
    if (folder.parent === fid) {
      total += 1;
    }
  }
  return total;
}

function descendantRows(state, fid) {
  const rows = [];
  const frontier = [fid];
  while (frontier.length > 0) {
    const current = frontier.shift();
    for (const folder of state.folders) {
      if (folder.parent === current) {
        rows.push(folder);
        frontier.push(folder.id);
      }
    }
  }
  return rows;
}

function insertFolder(state, folder) {
  state.folders.push(folder);
}

function removeFolder(state, folder) {
  const at = state.folders.indexOf(folder);
  if (at >= 0) {
    state.folders.splice(at, 1);
  }
  return folder;
}

module.exports = {
  MAX_FOLDERS,
  MAX_HISTORY,
  MAX_DEPTH,
  newState,
  findFolder,
  folderPath,
  folderDepth,
  pathExists,
  childCount,
  descendantRows,
  insertFolder,
  removeFolder,
};
