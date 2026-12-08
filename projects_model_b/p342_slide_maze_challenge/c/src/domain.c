#include "common.h"

bool dom_inside(const Level *level, Coord p)
{
    return p.x >= 0 && p.x < level->w && p.y >= 0 && p.y < level->h;
}

bool dom_has_cell(const Coord *cells, int count, Coord p)
{
    for (int i = 0; i < count; i += 1) {
        if (cells[i].x == p.x && cells[i].y == p.y) {
            return true;
        }
    }
    return false;
}

int dom_star_count(const Level *level)
{
    return level->nstars;
}

int dom_cell_index(const Level *level, Coord p)
{
    return p.y * level->w + p.x;
}

static bool valid_id(const char *id)
{
    size_t len = strlen(id);
    if (len == 0 || len > 16) {
        return false;
    }
    return strpbrk(id, "=,:") == NULL;
}

static bool copy_feature(const Coord *src, int count, Coord *dst, int *out_count,
                         const Level *level)
{
    for (int i = 0; i < count; i += 1) {
        if (!dom_inside(level, src[i])) {
            return false;
        }
        if (dom_has_cell(dst, i, src[i])) {
            return false;
        }
        dst[i] = src[i];
    }
    *out_count = count;
    return true;
}

StatusCode dom_build_level(const char *id, int w, int h, Coord start, Coord exit,
                           const Coord *walls, int nwalls, const Coord *traps,
                           int ntraps, const Coord *stars, int nstars, Level *out)
{
    Level level;
    memset(&level, 0, sizeof(level));
    if (!valid_id(id)) {
        return ST_DOMAIN;
    }
    if (w < 2 || w > 12 || h < 2 || h > 12) {
        return ST_DOMAIN;
    }
    strncpy(level.id, id, sizeof(level.id) - 1);
    level.w = w;
    level.h = h;
    level.start = start;
    level.exit = exit;
    if (!dom_inside(&level, start) || !dom_inside(&level, exit)) {
        return ST_DOMAIN;
    }
    if (start.x == exit.x && start.y == exit.y) {
        return ST_DOMAIN;
    }
    if (nwalls > DOM_MAX_FEATURES || ntraps > DOM_MAX_FEATURES ||
        nstars > DOM_MAX_FEATURES) {
        return ST_DOMAIN;
    }
    if (!copy_feature(walls, nwalls, level.walls, &level.nwalls, &level) ||
        !copy_feature(traps, ntraps, level.traps, &level.ntraps, &level) ||
        !copy_feature(stars, nstars, level.stars, &level.nstars, &level)) {
        return ST_DOMAIN;
    }
    for (int i = 0; i < level.nwalls; i += 1) {
        if (dom_has_cell(level.traps, level.ntraps, level.walls[i])) {
            return ST_DOMAIN;
        }
    }
    if (dom_has_cell(level.walls, level.nwalls, start) ||
        dom_has_cell(level.traps, level.ntraps, start)) {
        return ST_DOMAIN;
    }
    if (dom_has_cell(level.walls, level.nwalls, exit) ||
        dom_has_cell(level.traps, level.ntraps, exit)) {
        return ST_DOMAIN;
    }
    for (int i = 0; i < level.nstars; i += 1) {
        Coord star = level.stars[i];
        if (dom_has_cell(level.walls, level.nwalls, star) ||
            dom_has_cell(level.traps, level.ntraps, star) ||
            (star.x == start.x && star.y == start.y) ||
            (star.x == exit.x && star.y == exit.y)) {
            return ST_DOMAIN;
        }
    }
    *out = level;
    return ST_OK;
}

void dom_new_run(const Level *level, int run_id, RunState *out)
{
    memset(out, 0, sizeof(*out));
    out->level = *level;
    out->run_id = run_id;
    out->pos = level->start;
    out->status = DOM_ACTIVE;
    out->ticks = 0;
    out->moves = 0;
    out->finalized = false;
}

void dom_capture(const RunState *run, Snapshot *out)
{
    out->pos = run->pos;
    out->status = run->status;
    out->ticks = run->ticks;
    out->moves = run->moves;
    memcpy(out->collected, run->collected, sizeof(out->collected));
    out->finalized = run->finalized;
}

void dom_restore(RunState *run, const Snapshot *snap)
{
    run->pos = snap->pos;
    run->status = snap->status;
    run->ticks = snap->ticks;
    run->moves = snap->moves;
    memcpy(run->collected, snap->collected, sizeof(run->collected));
    run->finalized = snap->finalized;
}

const char *dom_status_text(DomStatus status)
{
    if (status == DOM_CLEARED) {
        return "CLEARED";
    }
    if (status == DOM_TRAPPED) {
        return "TRAPPED";
    }
    return "ACTIVE";
}
