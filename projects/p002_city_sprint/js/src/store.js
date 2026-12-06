"use strict";

const TRACK_LEN = 5000;
const MAX_CAPACITY = 64;
const MAX_NAME = 20;

function newRacer(rid, name, speed, handling, stamina) {
    return {
        rid,
        name,
        speed,
        handling,
        stamina,
        progress: 0,
        finished: false,
        finish_tick: 0
    };
}

function newState() {
    return {
        capacity: 0,
        initialized: false,
        elapsed: 0,
        racers: []
    };
}

function resetState(state, capacity) {
    state.capacity = capacity;
    state.initialized = true;
    state.elapsed = 0;
    state.racers = [];
}

function findRacer(state, rid) {
    for (const racer of state.racers) {
        if (racer.rid === rid) {
            return racer;
        }
    }
    return undefined;
}

function canAdd(state, rid) {
    if (!state.initialized) {
        return "STATE";
    }
    if (state.racers.length >= state.capacity) {
        return "FULL";
    }
    if (findRacer(state, rid) !== undefined) {
        return "DUP";
    }
    return null;
}

function addRacer(state, racer) {
    state.racers.push(racer);
}

function removeRacer(state, rid) {
    for (let index = 0; index < state.racers.length; index += 1) {
        if (state.racers[index].rid === rid) {
            const racer = state.racers[index];
            state.racers.splice(index, 1);
            return racer;
        }
    }
    return null;
}

function copyState(state) {
    return {
        capacity: state.capacity,
        initialized: state.initialized,
        elapsed: state.elapsed,
        racers: state.racers.map((racer) => ({ ...racer }))
    };
}

function restoreState(state, snapshot) {
    state.capacity = snapshot.capacity;
    state.initialized = snapshot.initialized;
    state.elapsed = snapshot.elapsed;
    state.racers = snapshot.racers.map((racer) => ({ ...racer }));
}

module.exports = {
    TRACK_LEN,
    MAX_CAPACITY,
    MAX_NAME,
    newRacer,
    newState,
    resetState,
    findRacer,
    canAdd,
    addRacer,
    removeRacer,
    copyState,
    restoreState
};
