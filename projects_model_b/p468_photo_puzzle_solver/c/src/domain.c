#include "common.h"

void dom_make_piece(Piece *piece, const char *id, const char *cat, int target_slot, int target_rot) {
    memset(piece, 0, sizeof(*piece));
    strncpy(piece->id, id, NAME_LEN);
    piece->id[NAME_LEN] = '\0';
    strncpy(piece->cat, cat, NAME_LEN);
    piece->cat[NAME_LEN] = '\0';
    piece->target_slot = target_slot;
    piece->target_rot = target_rot;
}

int dom_fit(const Piece *piece) {
    int slot_part = piece->slot == piece->target_slot ? 120 : 0;
    int rot_part = piece->rot == piece->target_rot ? 80 : 0;
    return slot_part + rot_part;
}

int dom_score(const Piece *piece) {
    int score = dom_fit(piece) - 10 * piece->hints;
    return score > 0 ? score : 0;
}

const char *dom_state(const Piece *piece) {
    if (piece->slot == 0) return "pending";
    if (piece->slot == piece->target_slot && piece->rot == piece->target_rot) return "solved";
    if (piece->slot == piece->target_slot) return "aligned";
    if (piece->rot == piece->target_rot) return "twisted";
    return "misplaced";
}
