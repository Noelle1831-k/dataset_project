"use strict";

function sortFiles(files) {
  return files.slice().sort((left, right) => {
    if (left.size !== right.size) {
      return right.size - left.size;
    }
    if (left.name !== right.name) {
      return left.name < right.name ? -1 : 1;
    }
    return left.id - right.id;
  });
}

function groupKey(item, kind) {
  if (kind === "content") {
    return item.size + ":" + item.hash;
  }
  if (kind === "name") {
    return item.name;
  }
  return String(item.size);
}

function groupDuplicates(files, kind) {
  const buckets = new Map();
  for (const item of files) {
    const key = groupKey(item, kind);
    if (!buckets.has(key)) {
      buckets.set(key, []);
    }
    buckets.get(key).push(item);
  }
  const groups = [];
  for (const [key, members] of buckets) {
    if (members.length < 2) {
      continue;
    }
    let total = 0;
    let largest = 0;
    for (const item of members) {
      total += item.size;
      if (item.size > largest) {
        largest = item.size;
      }
    }
    groups.push({ key: key, files: members, wasted: total - largest });
  }
  groups.sort((left, right) => {
    if (left.wasted !== right.wasted) {
      return right.wasted - left.wasted;
    }
    return left.key < right.key ? -1 : 1;
  });
  return groups;
}

function formatDuplicates(files, kind) {
  const groups = groupDuplicates(files, kind);
  let wasted = 0;
  for (const group of groups) {
    wasted += group.wasted;
  }
  const lines = ["GROUPS " + groups.length + " wasted=" + wasted];
  for (const group of groups) {
    const ids = group.files.map((item) => item.id).sort((a, b) => a - b);
    lines.push("GROUP " + group.key + " files=" + group.files.length + " wasted=" + group.wasted);
    lines.push("MEMBERS " + ids.join(" "));
  }
  return lines;
}

module.exports = { sortFiles, groupKey, groupDuplicates, formatDuplicates };
