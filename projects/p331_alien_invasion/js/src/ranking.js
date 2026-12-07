"use strict";

function compareId(left, right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

function orderById(aliens) {
    return aliens.slice().sort((left, right) => compareId(left.ident, right.ident));
}

function rankTop(aliens, limit) {
    const ordered = aliens.slice().sort((left, right) => {
        if (left.threat !== right.threat) {
            return right.threat - left.threat;
        }
        if (left.distance !== right.distance) {
            return left.distance - right.distance;
        }
        return compareId(left.ident, right.ident);
    });
    if (limit >= ordered.length) {
        return ordered;
    }
    return ordered.slice(0, limit);
}

function threatBand(alien) {
    if (alien.threat >= 80) {
        return 4;
    }
    if (alien.threat >= 50) {
        return 3;
    }
    if (alien.threat >= 25) {
        return 2;
    }
    return 1;
}

function highestThreat(aliens) {
    let best = 0;
    for (const alien of aliens) {
        if (alien.threat > best) {
            best = alien.threat;
        }
    }
    return best;
}

module.exports = { compareId, orderById, rankTop, threatBand, highestThreat };
