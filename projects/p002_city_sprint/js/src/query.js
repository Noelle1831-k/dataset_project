"use strict";

function racerLine(racer) {
    const status = racer.finished ? 1 : 0;
    return "RACER " + racer.rid + " " + racer.name + " " + racer.progress + " " +
        racer.stamina + " " + status + " " + racer.finish_tick;
}

function printRacer(racer) {
    console.log(racerLine(racer));
}

function queryOne(state, rid) {
    for (const racer of state.racers) {
        if (racer.rid === rid) {
            return racer;
        }
    }
    return null;
}

function matchingRacers(state, minimum) {
    const selected = [];
    for (const racer of state.racers) {
        if (racer.progress >= minimum) {
            selected.push(racer);
        }
    }
    selected.sort((left, right) => left.rid - right.rid);
    return selected;
}

function queryAll(state, minimum) {
    const selected = matchingRacers(state, minimum);
    console.log("COUNT " + selected.length);
    for (const racer of selected) {
        console.log(racerLine(racer));
    }
    return selected.length;
}

module.exports = { racerLine, printRacer, queryOne, matchingRacers, queryAll };
