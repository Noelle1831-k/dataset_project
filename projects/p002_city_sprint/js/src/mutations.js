"use strict";

const store = require("./store");

function addRacer(state, rid, name, speed, handling, stamina) {
    if (!state.initialized) {
        return "STATE";
    }
    if (state.racers.length >= state.capacity) {
        return "FULL";
    }
    for (const racer of state.racers) {
        if (racer.rid === rid) {
            return "DUP";
        }
    }
    state.racers.push(store.newRacer(rid, name, speed, handling, stamina));
    return null;
}

function deleteRacer(state, rid) {
    if (!state.initialized) {
        return "STATE";
    }
    for (let index = 0; index < state.racers.length; index += 1) {
        if (state.racers[index].rid === rid) {
            state.racers.splice(index, 1);
            return null;
        }
    }
    return "NOTFOUND";
}

function beforeProgress(before, rid) {
    for (const item of before) {
        if (item[0] === rid) {
            return item[1];
        }
    }
    return 0;
}

function draftBonus(racer, before) {
    let bonus = 0;
    for (const item of before) {
        if (item[0] === racer.rid || item[2]) {
            continue;
        }
        const gap = item[1] - beforeProgress(before, racer.rid);
        if (gap > 0 && gap <= 120) {
            bonus = 10;
            break;
        }
    }
    return bonus;
}

function stepRace(state, ticks) {
    if (!state.initialized) {
        return "STATE";
    }
    if (ticks < 1 || ticks > 200) {
        return "ARG";
    }
    for (let tick = 0; tick < ticks; tick += 1) {
        const before = state.racers.map((racer) => [racer.rid, racer.progress, racer.finished]);
        const absoluteTick = state.elapsed + 1;
        for (const racer of state.racers) {
            if (racer.finished) {
                continue;
            }
            const bonus = draftBonus(racer, before);
            let penalty = 0;
            if ((absoluteTick + racer.rid) % 5 === 0) {
                penalty = 40 - racer.handling * 3;
                if (penalty < 0) {
                    penalty = 0;
                }
            }
            let gain = racer.speed + Math.floor(racer.stamina / 20) - penalty + bonus;
            if (gain < 1) {
                gain = 1;
            }
            racer.progress += gain;
            if (racer.stamina > 0) {
                racer.stamina -= 1;
            }
            if (racer.progress >= store.TRACK_LEN && !racer.finished) {
                racer.finished = true;
                racer.finish_tick = absoluteTick;
            }
        }
        state.elapsed += 1;
    }
    return null;
}

module.exports = { addRacer, deleteRacer, stepRace };
