"use strict";

const ADD = "ADD";
const DROP = "DROP";
const SIGNAL = "SIGNAL";
const STEP = "STEP";

class Recorder {
  constructor() {
    this.stack = [];
  }

  recordAdd(roadId, cost) {
    this.stack.push({ kind: ADD, id: roadId, cost: cost });
  }

  recordDrop(road, index, refund) {
    this.stack.push({ kind: DROP, road: road, index: index, refund: refund });
  }

  recordSignal(node, previous) {
    this.stack.push({ kind: SIGNAL, node: node, prev: previous });
  }

  recordStep(snapshot) {
    this.stack.push({ kind: STEP, snap: snapshot });
  }

  undo(city) {
    if (this.stack.length === 0) {
      return null;
    }
    const action = this.stack.pop();
    if (action.kind === ADD) {
      const index = city.roadIndex(action.id);
      if (index >= 0) {
        city.dropRoad(index);
      }
      city.budget += action.cost;
    } else if (action.kind === DROP) {
      city.insertRoad(action.index, action.road);
      city.budget -= action.refund;
    } else if (action.kind === SIGNAL) {
      if (action.prev === null) {
        city.clearSignal(action.node);
      } else {
        city.setSignal(action.node, action.prev.green, action.prev.cycle);
      }
    } else {
      replayStep(city, action.snap);
    }
    return action.kind;
  }
}

function snapshotStep(city, movedBefore) {
  const roads = city.roads.map((road) => [road.queue, road.flow, road.moved]);
  return { tick: city.tick, arrived: city.arrived, moved: city.moved,
    delay: city.delay, peak: city.peak, movedBefore: movedBefore, roads: roads };
}

function replayStep(city, snap) {
  city.tick = snap.tick;
  city.arrived = snap.arrived;
  city.moved = snap.moved;
  city.delay = snap.delay;
  city.peak = snap.peak;
  let index = 0;
  while (index < city.roads.length && index < snap.roads.length) {
    const road = city.roads[index];
    road.queue = snap.roads[index][0];
    road.flow = snap.roads[index][1];
    road.moved = snap.roads[index][2];
    index += 1;
  }
}

module.exports = { ADD, DROP, SIGNAL, STEP, Recorder, snapshotStep, replayStep };
