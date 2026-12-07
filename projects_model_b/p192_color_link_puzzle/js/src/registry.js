"use strict";

const { createLink } = require("./domain");

function createRegistry() {
    const state = { chains: new Map(), nextSeq: 1 };
    return {
        add(color, size, score, combo) {
            const link = createLink(state.nextSeq, color, size, score, combo);
            state.chains.set(link.id, link);
            state.nextSeq += 1;
            return link;
        },
        get(id) {
            return state.chains.get(id);
        },
        removeLast(id) {
            state.chains.delete(id);
            if (state.nextSeq > 1) state.nextSeq -= 1;
        },
        allLinks() {
            return Array.from(state.chains.values()).sort((a, b) => a.seq - b.seq);
        },
        count() {
            return state.chains.size;
        },
        totalSize() {
            return Array.from(state.chains.values()).reduce((sum, link) => sum + link.size, 0);
        },
    };
}

module.exports = { createRegistry };
