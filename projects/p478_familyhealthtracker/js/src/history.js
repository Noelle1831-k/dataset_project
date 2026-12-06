"use strict";

const data = require("./store");

function pushHistory(st, entry) {
    st.history.push(entry);
    if (st.history.length > data.HISTORY_LIMIT) {
        st.history.shift();
    }
}

function removeVital(st, seq) {
    let index = st.vitals.length - 1;
    while (index >= 0) {
        if (st.vitals[index].seq === seq) {
            st.vitals.splice(index, 1);
            return;
        }
        index -= 1;
    }
}

function undoLast(st) {
    if (st.history.length === 0) {
        return "ERR E_EMPTY";
    }
    const entry = st.history.pop();
    const kind = entry.type;
    if (kind === "M_ADD") {
        if (st.members[entry.mid]) {
            delete st.members[entry.mid];
        }
    } else if (kind === "M_SET") {
        const current = st.members[entry.mid];
        if (current) {
            current.name = entry.oldName;
            current.age = entry.oldAge;
        }
    } else if (kind === "M_DEL") {
        st.members[entry.mid] = { id: entry.mid, name: entry.name, age: entry.age };
    } else if (kind === "V_ADD") {
        removeVital(st, entry.seq);
    } else if (kind === "G_SET") {
        const key = data.goalKey(entry.mid, entry.kind);
        if (entry.hadOld) {
            st.goals[key] = { mid: entry.mid, kind: entry.kind,
                target: entry.oldTarget, deadline: entry.oldDeadline };
        } else if (st.goals[key]) {
            delete st.goals[key];
        }
    } else if (kind === "E_ADD") {
        if (st.events[entry.eid]) {
            delete st.events[entry.eid];
        }
    } else if (kind === "E_DONE") {
        const current = st.events[entry.eid];
        if (current) {
            current.done = false;
            current.doneDay = -1;
        }
    }
    return "OK UNDO " + kind;
}

module.exports = { pushHistory, undoLast };
