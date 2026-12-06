"use strict";

function rankKey(racer) {
    if (racer.finished) {
        return [0, racer.finish_tick, racer.rid];
    }
    return [1, -racer.progress, racer.rid];
}

function compareRank(left, right) {
    const a = rankKey(left);
    const b = rankKey(right);
    if (a[0] !== b[0]) {
        return a[0] - b[0];
    }
    if (a[1] !== b[1]) {
        return a[1] - b[1];
    }
    return a[2] - b[2];
}

function ranked(state) {
    return state.racers.slice().sort(compareRank);
}

function leader(state) {
    const ordered = ranked(state);
    if (ordered.length === 0) {
        return null;
    }
    return ordered[0];
}

function finishedCount(state) {
    let count = 0;
    for (const racer of state.racers) {
        if (racer.finished) {
            count += 1;
        }
    }
    return count;
}

function bestProgress(state) {
    let best = 0;
    for (const racer of state.racers) {
        if (racer.progress > best) {
            best = racer.progress;
        }
    }
    return best;
}

function printRank(state, limit) {
    const ordered = ranked(state);
    const shown = Math.min(limit, ordered.length);
    console.log("RANK " + shown);
    for (let place = 1; place <= shown; place += 1) {
        const racer = ordered[place - 1];
        const status = racer.finished ? "FIN" : "RUN";
        console.log(place + " " + racer.rid + " " + racer.progress + " " + status);
    }
}

module.exports = {
    rankKey,
    compareRank,
    ranked,
    leader,
    finishedCount,
    bestProgress,
    printRank
};
