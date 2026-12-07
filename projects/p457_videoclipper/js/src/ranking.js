"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function compareRank(left, right) {
    const leftDuration = left.end - left.start;
    const rightDuration = right.end - right.start;
    if (leftDuration !== rightDuration) {
        return rightDuration - leftDuration;
    }
    if (left.start !== right.start) {
        return left.start - right.start;
    }
    return storeModule.compareIds(left.id, right.id);
}

function rankedLines(book, countText) {
    const count = parser.parseIntStrict(countText);
    if (count === null) {
        return ["ERR ARG"];
    }
    if (count <= 0 || count > 1000) {
        return ["ERR RANGE"];
    }
    const ordered = book.allClips();
    ordered.sort(compareRank);
    const lines = [];
    let position = 1;
    for (const clip of ordered) {
        if (position > count) {
            break;
        }
        const duration = clip.end - clip.start;
        lines.push("RANK " + String(position) + " " + clip.id + " " + String(duration));
        position += 1;
    }
    if (lines.length === 0) {
        return ["NONE"];
    }
    return lines;
}

module.exports = { compareRank, rankedLines };
