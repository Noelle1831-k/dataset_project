"use strict";

const { KINDS, KIND_SPEED, createState, buildAlien, damageAlien, stateHeader, alienLine } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { filterRoster, topAliens } = require("./search");
const { describeStats } = require("./metrics");

function createEngine() {
  let state = { width: 9, wave: 1, tick: 0, score: 0, shipX: 4, shields: 3, initialized: false, gameOver: false };
  const registry = createRegistry();
  const journal = createJournal();

  function frame() {
    return { state: { ...state }, registry: registry.exportData() };
  }

  function commit() {
    journal.capture(frame());
  }

  function restore(snapshot) {
    state = { ...snapshot.state };
    registry.restore(snapshot.registry);
  }

  function initialize(width, shields) {
    state = createState(width, shields);
    registry.reset();
    journal.reset(frame());
    return [`OK INIT width=${width} shields=${shields} wave=1 tick=0`];
  }

  function spawn(kind, x, hp) {
    if (!state.initialized) return ["ERR STATE"];
    if (x >= state.width) return ["ERR RANGE"];
    if (registry.count() >= registry.maxAliens) return ["ERR LIMIT"];
    const alien = buildAlien(registry.exportData().nextId, kind, x, hp);
    registry.add(alien);
    commit();
    return [`OK SPAWN id=${alien.aid} kind=${alien.kind} x=${alien.x} hp=${alien.hp} points=${alien.points}`];
  }

  function move(delta) {
    if (!state.initialized) return ["ERR STATE"];
    const target = state.shipX + delta;
    if (target < 0 || target >= state.width) return ["ERR BOUNDS"];
    state.shipX = target;
    commit();
    return [`OK MOVE x=${target}`];
  }

  function fire(aid) {
    if (!state.initialized) return ["ERR STATE"];
    const alien = registry.get(aid);
    if (alien === undefined) return ["ERR NOT_FOUND"];
    if (!alien.alive) return ["ERR DEAD"];
    const destroyed = damageAlien(alien, 1);
    if (destroyed) state.score += alien.points;
    commit();
    return [`OK FIRE id=${aid} hp=${alien.hp} destroyed=${destroyed ? 1 : 0} score=${state.score}`];
  }

  function step(count) {
    if (!state.initialized) return ["ERR STATE"];
    for (let pass = 0; pass < count; pass += 1) {
      state.tick += 1;
      for (const alien of registry.aliveSorted()) {
        const speed = KIND_SPEED[alien.kind];
        if (state.tick % speed !== 0) continue;
        const direction = (alien.aid + state.tick) % 2 === 0 ? 1 : -1;
        let target = alien.x + direction;
        if (target < 0 || target >= state.width) target = alien.x - direction;
        alien.x = target;
      }
    }
    commit();
    return [`OK STEP n=${count} tick=${state.tick} alive=${registry.aliveCount()}`];
  }

  function rollback(steps) {
    if (!state.initialized) return ["ERR STATE"];
    const snapshot = journal.rollback(steps);
    if (snapshot === undefined) return ["ERR EMPTY"];
    restore(snapshot);
    return [`OK ROLLBACK steps=${steps} tick=${state.tick} score=${state.score}`];
  }

  function report(view, kind, limit) {
    if (!state.initialized) return ["ERR STATE"];
    const rows = registry.allSorted();
    if (view === "state") {
      return [stateHeader(state, registry.aliveCount(), registry.count())];
    }
    if (view === "roster") {
      const chosen = filterRoster(rows, kind);
      const lines = chosen.map((alien) => alienLine(alien));
      lines.push(`END ROSTER count=${chosen.length}`);
      return lines;
    }
    if (view === "stats") {
      return [describeStats(rows, registry)];
    }
    if (view === "top") {
      const lines = [];
      for (const alien of topAliens(rows, limit)) {
        lines.push(`TOP rank=${lines.length + 1} id=${alien.aid} points=${alien.points} kind=${alien.kind}`);
      }
      lines.push(`END TOP count=${lines.length}`);
      return lines;
    }
    return ["ERR ARG"];
  }

  return { initialize, spawn, move, fire, step, rollback, report, kinds: KINDS };
}

module.exports = { createEngine };
