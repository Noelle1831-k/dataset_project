#include "app.h"

static void report_error(State *state, const char *message)
{
    state->stats.failed += 1;
    puts(message);
}

static void run_init(State *state, int level)
{
    reset_state(state, level);
    printf("INIT level=%d rows=%d cols=%d player=0,0 exit=%d,%d blocks=%d\n",
           level, state->core.rows, state->core.cols,
           state->core.er, state->core.ec, state->core.block_count);
}

static void run_block(State *state, const Parsed *parsed)
{
    if (strcmp(parsed->action, "ADD") == 0) {
        int r = parsed->i[0];
        int c = parsed->i[1];
        int w = parsed->i[2];
        int h = parsed->i[3];
        const char *error = add_block(state, parsed->id, r, c, w, h);
        if (error != NULL) {
            report_error(state, error);
            return;
        }
        printf("BLOCK ADD id=%s r=%d c=%d w=%d h=%d\n",
               parsed->id, r, c, w, h);
        return;
    }
    if (strcmp(parsed->action, "DEL") == 0) {
        const char *error = delete_block(state, parsed->id);
        if (error != NULL) {
            report_error(state, error);
            return;
        }
        printf("BLOCK DEL id=%s\n", parsed->id);
        return;
    }
    int steps = parsed->i[2];
    const char *error = slide_block(state, parsed->id, parsed->i[0],
                                    parsed->i[1], steps);
    if (error != NULL) {
        report_error(state, error);
        return;
    }
    int index = find_block(state, parsed->id);
    const Block *block = &state->core.blocks[index];
    printf("BLOCK MOVE id=%s dir=%s steps=%d r=%d c=%d\n",
           parsed->id, parsed->direction, steps, block->r, block->c);
}

static void run_move(State *state, const Parsed *parsed)
{
    const char *error = move_player(state, parsed->i[0], parsed->i[1]);
    if (error != NULL) {
        report_error(state, error);
        return;
    }
    printf("MOVE dir=%s player=%d,%d moves=%d status=%s\n",
           parsed->direction, state->core.pr, state->core.pc,
           state->core.moves, state->core.status == 2 ? "ESCAPED" : "ACTIVE");
}

static void run_undo(State *state, int count)
{
    if (!undo(state, count)) {
        report_error(state, "ERR UNDO_LIMIT");
        return;
    }
    printf("UNDO n=%d status=%s player=%d,%d history=%d\n",
           count, state->core.status == 2 ? "ESCAPED" : "ACTIVE",
           state->core.pr, state->core.pc, state->history_count);
}

static void run_state(State *state, const Parsed *parsed)
{
    char out[OUT_LEN];
    if (strcmp(parsed->action, "ALL") == 0) {
        state_summary(state, out);
        puts(out);
        return;
    }
    if (strcmp(parsed->action, "BLOCK") == 0) {
        if (!block_info(state, parsed->id, out)) {
            report_error(state, "ERR NO_BLOCK");
            return;
        }
        puts(out);
        return;
    }
    cell_info(state, parsed->i[0], parsed->i[1], out);
    puts(out);
}

static void dispatch(State *state, const Parsed *parsed)
{
    if (strcmp(parsed->command, "INIT") == 0) {
        run_init(state, parsed->i[0]);
    } else if (strcmp(parsed->command, "BLOCK") == 0) {
        run_block(state, parsed);
    } else if (strcmp(parsed->command, "MOVE") == 0) {
        run_move(state, parsed);
    } else if (strcmp(parsed->command, "UNDO") == 0) {
        run_undo(state, parsed->i[0]);
    } else if (strcmp(parsed->command, "STATE") == 0) {
        if (state->core.status == 0) {
            report_error(state, "ERR STATE");
            return;
        }
        run_state(state, parsed);
    } else if (strcmp(parsed->command, "STATS") == 0) {
        char out[OUT_LEN];
        stats_line(state, out);
        puts(out);
    } else if (strcmp(parsed->command, "RANK") == 0) {
        char lines[MAX_BATCH][OUT_LEN];
        int count = 0;
        rank_records(state, parsed->i[0], lines, &count, MAX_BATCH);
        for (int i = 0; i < count; i += 1) {
            puts(lines[i]);
        }
    }
}

int main(void)
{
    State state;
    char line[LINE_LEN];
    char parts[MAX_TOKENS][TOKEN_LEN];
    make_state(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, parts, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        Parsed parsed;
        if (!route_line(parts, count, &parsed)) {
            report_error(&state, "ERR ARG");
            continue;
        }
        if (strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        dispatch(&state, &parsed);
    }
    return 0;
}
