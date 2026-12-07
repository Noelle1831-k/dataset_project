"use strict";

function createJournal() {
    const records = [];
    return {
        clear() {
            records.length = 0;
        },
        depth() {
            return records.length;
        },
        hasHistory() {
            return records.length > 0;
        },
        latestChainId() {
            return records.length ? records[records.length - 1].chainId : "NONE";
        },
        record(board, chainId) {
            records.push({ board: board, chainId });
        },
        replay(registry) {
            const entry = records.pop();
            registry.removeLast(entry.chainId);
            return entry.board;
        },
    };
}

module.exports = { createJournal };
