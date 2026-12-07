function kindScore(kind) {
  if (kind === "TEMPLE") {
    return 50;
  }
  if (kind === "MARKET") {
    return 20;
  }
  return 0;
}

function structureScore(item) {
  return item.level * 100 + item.workers * 3 + kindScore(item.kind);
}

function visibleItems(state, includeAll) {
  const out = [];
  for (let i = 0; i < state.items.length; i += 1) {
    const it = state.items[i];
    if (includeAll || it.active) {
      out.push(it);
    }
  }
  return out;
}

function sortById(items) {
  return items.slice().sort((a, b) => a.id - b.id);
}

function listLines(state, includeAll) {
  const items = sortById(visibleItems(state, includeAll));
  const lines = [];
  for (let i = 0; i < items.length; i += 1) {
    const it = items[i];
    const flag = it.active ? 1 : 0;
    lines.push(it.id + " " + it.kind + " " + it.level + " " + it.workers + " " + flag);
  }
  lines.push("END " + items.length);
  return lines;
}

function activeOfKind(state, kind) {
  const out = [];
  for (let i = 0; i < state.items.length; i += 1) {
    if (state.items[i].active && state.items[i].kind === kind) {
      out.push(state.items[i]);
    }
  }
  return out;
}

module.exports = { kindScore, structureScore, visibleItems, sortById, listLines, activeOfKind };
