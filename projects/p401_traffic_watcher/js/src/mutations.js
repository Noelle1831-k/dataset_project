"use strict";

const { intField, validId, validName } = require("./parser");
const { MAX_SEGMENTS, Segment } = require("./store");

function geometryArgs(tokens, start) {
    const lanes = intField(tokens[start], 1, 8);
    if (lanes.error) {
        return { geometry: null, error: lanes.error };
    }
    const length = intField(tokens[start + 1], 10, 100000);
    if (length.error) {
        return { geometry: null, error: length.error };
    }
    const speed = intField(tokens[start + 2], 10, 160);
    if (speed.error) {
        return { geometry: null, error: speed.error };
    }
    return { geometry: [lanes.value, length.value, speed.value], error: null };
}

function mutateAdd(tokens, store, history) {
    if (tokens.length !== 6) {
        return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    const name = tokens[2];
    if (!validId(sid) || !validName(name)) {
        return ["ERR SYNTAX"];
    }
    const parsed = geometryArgs(tokens, 3);
    if (parsed.error) {
        return [parsed.error];
    }
    if (store.has(sid)) {
        return ["ERR DUP"];
    }
    if (store.count() >= MAX_SEGMENTS) {
        return ["ERR FULL"];
    }
    const geometry = parsed.geometry;
    const segment = new Segment(sid, name, geometry[0], geometry[1], geometry[2]);
    segment.refresh();
    history.record("ADD", store);
    store.add(segment);
    return ["OK ADD " + sid + " " + segment.score + " " + segment.status];
}

function mutateUpd(tokens, store, history) {
    if (tokens.length !== 5) {
        return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    if (!validId(sid)) {
        return ["ERR SYNTAX"];
    }
    const segment = store.get(sid);
    if (segment === undefined) {
        return ["ERR NOTFOUND"];
    }
    const parsed = geometryArgs(tokens, 2);
    if (parsed.error) {
        return [parsed.error];
    }
    const geometry = parsed.geometry;
    history.record("UPD", store);
    segment.lanes = geometry[0];
    segment.length = geometry[1];
    segment.speed = geometry[2];
    segment.refresh();
    return ["OK UPD " + sid + " " + segment.score + " " + segment.status];
}

function mutateDel(tokens, store, history) {
    if (tokens.length !== 2) {
        return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    if (!validId(sid)) {
        return ["ERR SYNTAX"];
    }
    if (!store.has(sid)) {
        return ["ERR NOTFOUND"];
    }
    history.record("DEL", store);
    store.remove(sid);
    return ["OK DEL " + sid];
}

function mutateObs(tokens, store, history) {
    if (tokens.length !== 5) {
        return ["ERR SYNTAX"];
    }
    const sid = tokens[1];
    if (!validId(sid)) {
        return ["ERR SYNTAX"];
    }
    const segment = store.get(sid);
    if (segment === undefined) {
        return ["ERR NOTFOUND"];
    }
    const volume = intField(tokens[2], 0, 120000);
    if (volume.error) {
        return [volume.error];
    }
    const occupancy = intField(tokens[3], 0, 10000);
    if (occupancy.error) {
        return [occupancy.error];
    }
    const incidents = intField(tokens[4], 0, 5);
    if (incidents.error) {
        return [incidents.error];
    }
    history.record("OBS", store);
    segment.volume = volume.value;
    segment.occupancy = occupancy.value;
    segment.incidents = incidents.value;
    segment.refresh();
    return ["OK OBS " + sid + " " + segment.score + " " + segment.status
        + " " + segment.delay];
}

module.exports = {
    mutateAdd,
    mutateUpd,
    mutateDel,
    mutateObs,
};
