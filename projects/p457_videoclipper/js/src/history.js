"use strict";

const ACT_ADD = "add";
const ACT_TRIM = "trim";
const ACT_DELETE = "delete";

function recordAdd(store, clipId) {
    store.history.push({ action: ACT_ADD, id: clipId, item: null });
}

function recordChange(store, action, clip) {
    store.history.push({
        action: action,
        id: clip.id,
        item: Object.assign({}, clip),
    });
}

function canUndo(store, steps) {
    return steps > 0 && steps <= store.history.length;
}

function undo(store, steps) {
    if (!canUndo(store, steps)) {
        return false;
    }
    for (let index = 0; index < steps; index += 1) {
        const entry = store.history.pop();
        if (entry.action === ACT_ADD) {
            store.remove(entry.id);
        } else if (entry.action === ACT_TRIM || entry.action === ACT_DELETE) {
            if (entry.item !== null) {
                store.put(Object.assign({}, entry.item));
            }
        }
    }
    return true;
}

module.exports = { ACT_ADD, ACT_TRIM, ACT_DELETE, recordAdd, recordChange, canUndo, undo };
