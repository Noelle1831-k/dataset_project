"use strict";
// Token level parsing and number normalization helpers.

const MAX_CAT = 16;
const MAX_CENTS = 1e15;

function isIntegerToken(tok) {
    if (!tok) {
        return false;
    }
    const body = tok[0] === "-" ? tok.slice(1) : tok;
    if (body.length === 0) {
        return false;
    }
    for (let i = 0; i < body.length; i++) {
        const code = body.charCodeAt(i);
        if (code < 48 || code > 57) {
            return false;
        }
    }
    if (body.length > 1 && body[0] === "0") {
        return false;
    }
    return body.length < 16;
}

function toCents(tok) {
    if (!isIntegerToken(tok)) {
        return undefined;
    }
    return parseInt(tok, 10);
}

function validCat(cat) {
    if (!cat || cat.length > MAX_CAT) {
        return false;
    }
    for (let k = 0; k < cat.length; k++) {
        const c = cat[k];
        const ok = (c >= "a" && c <= "z") || (c >= "0" && c <= "9") || c === "_";
        if (!ok) {
            return false;
        }
    }
    return true;
}

function validId(ident) {
    if (!ident || ident.length > 12) {
        return false;
    }
    let k = 0;
    while (k < ident.length) {
        const c = ident[k];
        if (!((c >= "a" && c <= "z") || (c >= "A" && c <= "Z") || (c >= "0" && c <= "9") || c === "_" || c === "-")) {
            return false;
        }
        k++;
    }
    return true;
}

function tokenize(line) {
    return line.trim().split(/\s+/).filter((t) => t.length > 0);
}

module.exports = { MAX_CAT, MAX_CENTS, toCents, validCat, validId, tokenize };
