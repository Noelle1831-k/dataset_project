"use strict";
// Stateful puzzle operations expressed as structured result factories.
const { STATUS, createTile, createPath, chainOk, extendPath } = require("./domain");

function createOperations(reg, journal) {
  function success(words) {
    return { ok: true, lines: [words.join(" ")] };
  }

  function failure(code) {
    return { ok: false, code, lines: [code] };
  }

  function doInit(cap) {
    reg.reset(cap);
    journal.clear();
    return success([STATUS.OK, "INIT", cap]);
  }

  function doAdd(tid, num, x, y) {
    if (reg.find(tid) !== null) return failure(STATUS.DUP);
    if (reg.isFull()) return failure(STATUS.FULL);
    journal.record(reg.snapshot());
    reg.insert(createTile(tid, num, x, y));
    return success([STATUS.OK, "ADD", tid]);
  }

  function doLink(tid, nid) {
    if (tid === nid) return failure(STATUS.SELF);
    const head = reg.find(tid);
    const next = reg.find(nid);
    if (head === null || next === null) return failure(STATUS.NOT_FOUND);
    if (next.path !== 0) return failure(STATUS.USED);
    if (head.path !== 0) {
      const chain = reg.paths[head.path - 1];
      if (chain.tiles[chain.tiles.length - 1].tid !== tid) return failure(STATUS.STATE);
      if (!chainOk(head.num, next.num)) return failure(STATUS.CHAIN);
      journal.record(reg.snapshot());
      const score = extendPath(chain, next);
      next.path = head.path;
      reg.links += 1;
      return success([STATUS.OK, "LINK", tid, chain.tiles.length, score]);
    }
    journal.record(reg.snapshot());
    const chain = createPath(tid, head);
    chain.score = extendPath(chain, next);
    reg.paths.push(chain);
    head.path = reg.paths.length;
    next.path = head.path;
    reg.links += 1;
    return success([STATUS.OK, "LINK", tid, chain.tiles.length, chain.score]);
  }

  function doUndo(count) {
    const snap = journal.replay(count);
    if (snap === null) return failure(STATUS.EMPTY);
    reg.restore(snap);
    return success([STATUS.OK, "UNDO", count, journal.size()]);
  }

  function doInspect(tid) {
    const tile = reg.find(tid);
    if (tile === null) return failure(STATUS.NOT_FOUND);
    const chain = reg.pathOf(tile);
    let pos = 0;
    let len = 0;
    if (chain !== null) {
      len = chain.tiles.length;
      for (let index = 0; index < chain.tiles.length; index += 1) {
        if (chain.tiles[index].tid === tid) {
          pos = index + 1;
          break;
        }
      }
    }
    const words = ["OK INSPECT", `id=${tile.tid}`, `num=${tile.num}`, `x=${tile.x}`,
      `y=${tile.y}`, `path=${tile.path}`, `pos=${pos}`, `len=${len}`];
    return success(words);
  }

  return { doInit, doAdd, doLink, doUndo, doInspect };
}

module.exports = { createOperations };
