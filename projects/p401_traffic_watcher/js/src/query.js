"use strict";

const { STATUS_VALUES } = require("./parser");

function statusMatches(segment, wanted) {
    if (wanted === "ANY") {
        return true;
    }
    return segment.status === wanted;
}

function selectSegments(store, wanted) {
    const ids = Array.from(store.segments.keys()).sort();
    const chosen = [];
    for (let i = 0; i < ids.length; i += 1) {
        const segment = store.get(ids[i]);
        if (statusMatches(segment, wanted)) {
            chosen.push(segment);
        }
    }
    return chosen;
}

function countByStatus(segments) {
    const counts = { FREE: 0, MODERATE: 0, HEAVY: 0, SEVERE: 0 };
    for (const segment of segments) {
        if (counts[segment.status] !== undefined) {
            counts[segment.status] += 1;
        }
    }
    return counts;
}

function validFilter(value) {
    return value === "ANY" || STATUS_VALUES.indexOf(value) >= 0;
}

module.exports = {
    statusMatches,
    selectSegments,
    countByStatus,
    validFilter,
};
