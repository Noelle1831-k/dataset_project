"use strict";

function filterLinks(links, color = null, minSize = null) {
    return links.filter((link) => {
        if (color !== null && link.color !== color) return false;
        if (minSize !== null && link.size < minSize) return false;
        return true;
    });
}

function compareLinks(mode) {
    if (mode === "score") {
        return (a, b) => (b.score - a.score) || (b.size - a.size) || (a.seq - b.seq);
    }
    if (mode === "size") {
        return (a, b) => (b.size - a.size) || (b.score - a.score) || (a.seq - b.seq);
    }
    if (mode === "color") {
        return (a, b) => (a.color - b.color) || (b.score - a.score) || (a.seq - b.seq);
    }
    return (a, b) => a.seq - b.seq;
}

function selectLinks(links, mode = "score", limit = 10) {
    const copy = links.slice();
    copy.sort(compareLinks(mode));
    return copy.slice(0, limit);
}

function isValidSort(mode) {
    return ["id", "score", "size", "color"].includes(mode);
}

module.exports = { filterLinks, selectLinks, isValidSort };
