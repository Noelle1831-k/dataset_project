#include "common.h"

void met_piece_line(const Piece *piece, char *out, size_t cap) {
    snprintf(out, cap,
             "PIECE id=%s cat=%s target_slot=%d target_rot=%d slot=%d rot=%d state=%s fit=%d "
             "hints=%d moves=%d turns=%d score=%d",
             piece->id, piece->cat, piece->target_slot, piece->target_rot, piece->slot, piece->rot,
             dom_state(piece), dom_fit(piece), piece->hints, piece->moves, piece->turns, dom_score(piece));
}

void met_rank_line(int index, const Row *row, char *out, size_t cap) {
    int completion = (row->solved * 10000) / row->pieces;
    snprintf(out, cap, "RANK pos=%d cat=%s pieces=%d solved=%d score=%d completion=%d",
             index, row->cat, row->pieces, row->solved, row->score, completion);
}

void met_summary(const Registry *registry, char *out, size_t cap) {
    int i, placed = 0, solved = 0, aligned = 0, twisted = 0, misplaced = 0;
    int hints = 0, moves = 0, turns = 0, score = 0;
    for (i = 0; i < registry->count; ++i) {
        const Piece *piece = &registry->pieces[i];
        const char *state = dom_state(piece);
        if (strcmp(state, "solved") == 0) solved++;
        else if (strcmp(state, "aligned") == 0) aligned++;
        else if (strcmp(state, "twisted") == 0) twisted++;
        else if (strcmp(state, "pending") != 0) misplaced++;
        if (piece->slot > 0) placed++;
        hints += piece->hints;
        moves += piece->moves;
        turns += piece->turns;
        score += dom_score(piece);
    }
    snprintf(out, cap,
             "SUMMARY pieces=%d placed=%d solved=%d aligned=%d twisted=%d misplaced=%d "
             "hints=%d moves=%d turns=%d score=%d",
             registry->count, placed, solved, aligned, twisted, misplaced, hints, moves, turns, score);
}
