const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function fail(code) {
  console.log(`ERR ${code}`);
}

function collectFlow(state, origin, depth) {
  const queue = [{ id: origin, distance: 0 }];
  const seen = new Set([origin]);
  const found = [];
  let head = 0;
  while (head < queue.length) {
    const current = queue[head];
    head += 1;
    if (current.distance >= depth) {
      continue;
    }
    for (const other of store.neighbors(state, current.id)) {
      if (seen.has(other)) {
        continue;
      }
      seen.add(other);
      const note = store.getNote(state, other);
      const nodeDegree = store.degree(state, other);
      const item = {
        id: other,
        depth: current.distance + 1,
        score: ranking.flowScore(note, nodeDegree),
        degree: nodeDegree,
        priority: note.priority,
      };
      found.push(item);
      queue.push({ id: other, distance: current.distance + 1 });
    }
  }
  return found;
}

function cmdFlow(state, args) {
  if (args.length !== 2) {
    return fail("SYNTAX");
  }
  const [origin, depthText] = args;
  if (!parser.validId(origin)) {
    return fail("ID");
  }
  const depth = parser.parseDepth(depthText);
  if (depth === null) {
    return fail("DEPTH");
  }
  if (!store.hasNote(state, origin)) {
    return fail("NO_NOTE");
  }
  const items = collectFlow(state, origin, depth);
  ranking.sortFlow(items);
  console.log(`FLOW ${items.length}`);
  for (const item of items) {
    console.log(`NODE ${item.id} ${item.depth} ${item.score} ${item.degree} ${item.priority}`);
  }
}

module.exports = { fail, collectFlow, cmdFlow };
