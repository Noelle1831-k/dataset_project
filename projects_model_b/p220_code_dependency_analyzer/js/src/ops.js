// Stateful dependency operations and policy rules.
"use strict";

const domain = require("./domain");
const { renderOk, renderErr } = require("./metrics");

function createOperationEngine(registry) {
  let rejectedEdges = 0;
  let acceptedEdges = 0;
  let cycleAttempts = 0;

  function reachable(start, goal) {
    if (start === goal) {
      return true;
    }
    const seen = new Set([start]);
    const queue = [start];
    let head = 0;
    while (head < queue.length) {
      const cur = queue[head];
      head += 1;
      const node = registry.get(cur);
      if (node === undefined) {
        continue;
      }
      const next = Array.from(node.outEdges).sort();
      for (let i = 0; i < next.length; i += 1) {
        if (next[i] === goal) {
          return true;
        }
        if (!seen.has(next[i])) {
          seen.add(next[i]);
          queue.push(next[i]);
        }
      }
    }
    return false;
  }

  function register(name, loc) {
    const node = registry.addNode(name, loc);
    if (node === undefined) {
      return { ok: false, lines: [renderErr([domain.ERR_DUP, "REGISTER", name])] };
    }
    return { ok: true, lines: [renderOk(["REGISTERED", name, String(loc)])] };
  }

  function depend(src, dst) {
    if (!registry.has(src) || !registry.has(dst)) {
      return { ok: false, lines: [renderErr([domain.ERR_NOENT, "DEPEND", src, dst])] };
    }
    if (src === dst || registry.hasEdge(src, dst)) {
      rejectedEdges += 1;
      return { ok: false, lines: [renderErr([domain.ERR_EDGE, "DEPEND", src, dst])] };
    }
    if (reachable(dst, src)) {
      rejectedEdges += 1;
      cycleAttempts += 1;
      return { ok: false, lines: [renderErr([domain.ERR_CYCLE, "DEPEND", src, dst])] };
    }
    registry.addEdge(src, dst);
    acceptedEdges += 1;
    return {
      ok: true,
      lines: [renderOk(["DEPEND", src, dst, String(registry.edgeCount())])],
    };
  }

  function undepend(src, dst) {
    if (!registry.has(src) || !registry.has(dst)) {
      return { ok: false, lines: [renderErr([domain.ERR_NOENT, "UNDEPEND", src, dst])] };
    }
    if (!registry.dropEdge(src, dst)) {
      return { ok: false, lines: [renderErr([domain.ERR_NOENT, "UNDEPEND", src, dst])] };
    }
    return {
      ok: true,
      lines: [renderOk(["UNDEPEND", src, dst, String(registry.edgeCount())])],
    };
  }

  function remove(name) {
    if (!registry.has(name)) {
      return { ok: false, lines: [renderErr([domain.ERR_NOENT, "REMOVE", name])] };
    }
    const lost = registry.dropNode(name);
    return {
      ok: true,
      lines: [renderOk(["REMOVE", name, String(lost), String(registry.nodeCount())])],
    };
  }

  function analyze() {
    if (registry.isEmpty()) {
      return { ok: false, lines: [renderErr([domain.ERR_EMPTY, "ANALYZE"])] };
    }
    const nodes = registry.nodeCount();
    const edges = registry.edgeCount();
    const head = "ANALYZE nodes=" + nodes + " edges=" + edges + " cycles=0 roots=" +
      registry.roots().length + " leaves=" + registry.leaves().length + " density=" +
      domain.densityBp(nodes, edges);
    const lines = [renderOk([head])];
    registry.sortedEdges().forEach((edge) => {
      lines.push("EDGE " + domain.formatPair(edge[0], edge[1]));
    });
    return { ok: true, lines };
  }

  function counters() {
    return { rejectedEdges, acceptedEdges, cycleAttempts };
  }

  return { registry, register, depend, undepend, remove, analyze, reachable, counters };
}

module.exports = { createOperationEngine };
