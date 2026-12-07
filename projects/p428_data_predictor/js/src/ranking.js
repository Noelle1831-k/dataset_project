"use strict";

class Neighbor {
    constructor(recordId, target, distance) {
        this.id = recordId;
        this.y = target;
        this.distance = distance;
    }
}

function squaredDistance(row, x1, x2) {
    const dx = row.x1 - x1;
    const dy = row.x2 - x2;
    return dx * dx + dy * dy;
}

function nearest(store, x1, x2, k) {
    const candidates = [];
    for (const row of store.allRows()) {
        const distance = squaredDistance(row, x1, x2);
        candidates.push(new Neighbor(row.id, row.y, distance));
    }
    candidates.sort((left, right) => {
        if (left.distance !== right.distance) {
            return left.distance - right.distance;
        }
        return left.id - right.id;
    });
    const limit = Math.min(k, candidates.length);
    return candidates.slice(0, limit);
}

function lowerMedian(neighbors) {
    if (neighbors.length === 0) {
        return null;
    }
    const targets = neighbors.map((item) => item.y);
    targets.sort((left, right) => left - right);
    return targets[Math.floor((targets.length - 1) / 2)];
}

function predictionReply(store, k, x1, x2) {
    const chosen = nearest(store, x1, x2, k);
    if (chosen.length === 0) {
        return "ERR EMPTY";
    }
    const value = lowerMedian(chosen);
    const ids = chosen.map((item) => String(item.id)).join(" ");
    return `OK pred=${value} n=${chosen.length} ids=${ids}`;
}

module.exports = {
    Neighbor,
    squaredDistance,
    nearest,
    lowerMedian,
    predictionReply,
};
