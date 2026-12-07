"use strict";

const { MAX_SIDE, Tile } = require("./store");
const { clipInterval, parseIdentifier, parseInteger, parseScaledSpan, parseStyle } = require("./parser");
const { pushSnapshot } = require("./history");

function applyStyle(color, style) {
    if (style === 1) {
        return 255 - color;
    }
    if (style === 2) {
        return Math.floor(color / 2);
    }
    return color;
}

function commandCanvas(state, args) {
    if (args.length !== 2 && args.length !== 3) {
        return ["ERR SYNTAX"];
    }
    const width = parseInteger(args[0], 1, MAX_SIDE);
    if (width.error !== null) {
        return ["ERR " + width.error];
    }
    const height = parseInteger(args[1], 1, MAX_SIDE);
    if (height.error !== null) {
        return ["ERR " + height.error];
    }
    let style = { value: 0, error: null };
    if (args.length === 3) {
        style = parseStyle(args[2]);
        if (style.error !== null) {
            return ["ERR " + style.error];
        }
    }
    state.reset(width.value, height.value, style.value);
    return ["OK CANVAS " + width.value + " " + height.value + " " + style.value];
}

function commandTile(state, args) {
    if (!state.hasCanvas()) {
        return ["ERR NO_CANVAS"];
    }
    if (args.length !== 5) {
        return ["ERR SYNTAX"];
    }
    const tid = parseIdentifier(args[0]);
    if (tid === null) {
        return ["ERR BAD_ID"];
    }
    const color = parseInteger(args[1], 0, 255);
    if (color.error !== null) {
        return ["ERR " + color.error];
    }
    const width = parseInteger(args[2], 1, 32);
    if (width.error !== null) {
        return ["ERR " + width.error];
    }
    const height = parseInteger(args[3], 1, 32);
    if (height.error !== null) {
        return ["ERR " + height.error];
    }
    const focus = parseInteger(args[4], 0, 100);
    if (focus.error !== null) {
        return ["ERR " + focus.error];
    }
    const canvas = state.canvas;
    const tile = canvas.tileIndex.get(tid);
    let status = "UPDATED";
    if (tile === undefined) {
        const fresh = new Tile(tid, color.value, width.value, height.value, focus.value);
        canvas.tiles.push(fresh);
        canvas.tileIndex.set(tid, fresh);
        status = "CREATED";
    } else {
        tile.color = color.value;
        tile.width = width.value;
        tile.height = height.value;
        tile.focus = focus.value;
    }
    return ["OK TILE " + tid + " " + status];
}

function commandPlace(state, args) {
    if (!state.hasCanvas()) {
        return ["ERR NO_CANVAS"];
    }
    if (args.length !== 4) {
        return ["ERR SYNTAX"];
    }
    const tid = parseIdentifier(args[0]);
    if (tid === null) {
        return ["ERR BAD_ID"];
    }
    const canvas = state.canvas;
    const tile = canvas.tileIndex.get(tid);
    if (tile === undefined) {
        return ["ERR UNKNOWN_TILE"];
    }
    const x = parseInteger(args[1], -500, 500);
    if (x.error !== null) {
        return ["ERR " + x.error];
    }
    const y = parseInteger(args[2], -500, 500);
    if (y.error !== null) {
        return ["ERR " + y.error];
    }
    const scale = parseInteger(args[3], 25, 400);
    if (scale.error !== null) {
        return ["ERR " + scale.error];
    }
    const spanX = parseScaledSpan(tile.width, scale.value);
    const spanY = parseScaledSpan(tile.height, scale.value);
    const clipX = clipInterval(x.value, spanX, canvas.width);
    const clipY = clipInterval(y.value, spanY, canvas.height);
    if (clipX === null || clipY === null) {
        return ["ERR OUT_OF_CANVAS"];
    }
    pushSnapshot(canvas);
    const owner = canvas.tiles.indexOf(tile) + 1;
    const color = applyStyle(tile.color, canvas.style);
    const x1 = clipX[0];
    const x2 = clipX[1];
    const y1 = clipY[0];
    const y2 = clipY[1];
    for (let row = y1; row <= y2; row += 1) {
        for (let col = x1; col <= x2; col += 1) {
            canvas.colors[row][col] = color;
            canvas.owners[row][col] = owner;
        }
    }
    const area = (x2 - x1 + 1) * (y2 - y1 + 1);
    return ["OK PLACE " + tid + " " + area + " " + x1 + " " + y1 + " " + x2 + " " + y2];
}

function commandErase(state, args) {
    if (!state.hasCanvas()) {
        return ["ERR NO_CANVAS"];
    }
    if (args.length !== 4) {
        return ["ERR SYNTAX"];
    }
    const values = [];
    for (let index = 0; index < args.length; index += 1) {
        const value = parseInteger(args[index], 0, MAX_SIDE - 1);
        if (value.error !== null) {
            return ["ERR " + value.error];
        }
        values.push(value.value);
    }
    const x1 = values[0];
    const y1 = values[1];
    const x2 = values[2];
    const y2 = values[3];
    if (x1 > x2 || y1 > y2) {
        return ["ERR BAD_RECT"];
    }
    const canvas = state.canvas;
    if (x2 >= canvas.width || y2 >= canvas.height) {
        return ["ERR OUT_OF_CANVAS"];
    }
    let changed = 0;
    for (let row = y1; row <= y2; row += 1) {
        for (let col = x1; col <= x2; col += 1) {
            if (canvas.owners[row][col] !== 0 || canvas.colors[row][col] !== 0) {
                changed += 1;
            }
        }
    }
    if (changed > 0) {
        pushSnapshot(canvas);
        for (let row = y1; row <= y2; row += 1) {
            for (let col = x1; col <= x2; col += 1) {
                canvas.colors[row][col] = 0;
                canvas.owners[row][col] = 0;
            }
        }
    }
    return ["OK ERASE " + changed];
}

module.exports = { applyStyle, commandCanvas, commandTile, commandPlace, commandErase };
