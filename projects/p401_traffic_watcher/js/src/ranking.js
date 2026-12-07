"use strict";

const { selectSegments } = require("./query");

function rankSegments(segments) {
    if (segments.length < 2) {
        return segments.slice();
    }
    const ranked = segments.slice();
    ranked.sort((left, right) => {
        if (left.score !== right.score) {
            return right.score - left.score;
        }
        if (left.sid < right.sid) {
            return -1;
        }
        if (left.sid > right.sid) {
            return 1;
        }
        return 0;
    });
    return ranked;
}

function topSegments(store, limit, wanted) {
    const candidates = selectSegments(store, wanted);
    const ranked = rankSegments(candidates);
    return ranked.slice(0, limit);
}

function rankLine(position, segment) {
    return "RANK " + position + " " + segment.sid + " " + segment.score
        + " " + segment.status + " " + segment.delay + " " + segment.incidents;
}

function buildRankLines(segments) {
    const lines = [];
    let position = 1;
    for (const segment of segments) {
        lines.push(rankLine(position, segment));
        position += 1;
    }
    return lines;
}

module.exports = {
    rankSegments,
    topSegments,
    rankLine,
    buildRankLines,
};
