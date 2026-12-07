"use strict";

function floorDivide(total, count) {
    return Math.floor(total / count);
}

function sortedTargets(rows) {
    const values = [];
    for (const row of rows) {
        values.push(row.y);
    }
    values.sort((left, right) => left - right);
    return values;
}

function statsSnapshot(store) {
    const rows = store.allRows();
    const count = rows.length;
    if (count === 0) {
        return { count: 0 };
    }
    let sumX1 = 0;
    let sumX2 = 0;
    let sumY = 0;
    for (const row of rows) {
        sumX1 += row.x1;
        sumX2 += row.x2;
        sumY += row.y;
    }
    const targets = sortedTargets(rows);
    const middle = Math.floor((count - 1) / 2);
    return {
        count,
        mean_x1: floorDivide(sumX1, count),
        mean_x2: floorDivide(sumX2, count),
        mean_y: floorDivide(sumY, count),
        median_y: targets[middle],
        min_y: targets[0],
        max_y: targets[count - 1],
    };
}

function statsReply(store) {
    const snap = statsSnapshot(store);
    if (snap.count === 0) {
        return "OK count=0";
    }
    return `OK count=${snap.count} mean_x1=${snap.mean_x1} mean_x2=${snap.mean_x2} ` +
        `mean_y=${snap.mean_y} median_y=${snap.median_y} ` +
        `min_y=${snap.min_y} max_y=${snap.max_y}`;
}

module.exports = { floorDivide, sortedTargets, statsSnapshot, statsReply };
