#include "common.h"

static void err_line(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

static void register_piece(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap) {
    const char *keys[] = {"id", "slot", "rot", "cat"};
    const char *id, *cat;
    int slot = 0, rot = 0;
    Piece piece;
    if (!lex_exact(parsed, keys, 4)) { err_line(out, cap, "SYNTAX"); return; }
    id = lex_get(parsed, "id");
    cat = lex_get(parsed, "cat");
    if (!lex_name(id) || !lex_name(cat) || !lex_int(lex_get(parsed, "slot"), 1, 999, &slot) ||
        !lex_int(lex_get(parsed, "rot"), 0, 3, &rot)) { err_line(out, cap, "ARG"); return; }
    if (reg_find(registry, id) != NULL) { err_line(out, cap, "DUP"); return; }
    jrn_record(journal, registry);
    dom_make_piece(&piece, id, cat, slot, rot);
    reg_add(registry, &piece);
    snprintf(out, cap, "OK REGISTER id=%s pieces=%d", id, reg_size(registry));
}

static void place_piece(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap) {
    const char *keys[] = {"id", "slot", "rot"};
    const char *id;
    Piece *piece, *other;
    int slot = 0, rot = 0;
    if (!lex_exact(parsed, keys, 3)) { err_line(out, cap, "SYNTAX"); return; }
    id = lex_get(parsed, "id");
    if (!lex_name(id) || !lex_int(lex_get(parsed, "slot"), 1, 999, &slot) ||
        !lex_int(lex_get(parsed, "rot"), 0, 3, &rot)) { err_line(out, cap, "ARG"); return; }
    piece = reg_find(registry, id);
    if (piece == NULL) { err_line(out, cap, "NOT_FOUND"); return; }
    other = reg_occupant(registry, slot);
    if (other != NULL && other != piece) { err_line(out, cap, "OCCUPIED"); return; }
    jrn_record(journal, registry);
    reg_place(piece, slot, rot);
    snprintf(out, cap, "OK PLACE id=%s slot=%d rot=%d state=%s fit=%d", id, slot, rot, dom_state(piece), dom_fit(piece));
}

static void rotate_piece(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap) {
    const char *keys[] = {"id", "by"};
    const char *id;
    Piece *piece;
    int turns = 0;
    if (!lex_exact(parsed, keys, 2)) { err_line(out, cap, "SYNTAX"); return; }
    id = lex_get(parsed, "id");
    if (!lex_name(id) || !lex_int(lex_get(parsed, "by"), 1, 3, &turns)) { err_line(out, cap, "ARG"); return; }
    piece = reg_find(registry, id);
    if (piece == NULL) { err_line(out, cap, "NOT_FOUND"); return; }
    jrn_record(journal, registry);
    piece->rot = (piece->rot + turns) % 4;
    piece->turns++;
    snprintf(out, cap, "OK ROTATE id=%s rot=%d turns=%d fit=%d", id, piece->rot, piece->turns, dom_fit(piece));
}

static void hint_piece(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap) {
    const char *keys[] = {"id"};
    const char *id;
    Piece *piece;
    if (!lex_exact(parsed, keys, 1)) { err_line(out, cap, "SYNTAX"); return; }
    id = lex_get(parsed, "id");
    if (!lex_name(id)) { err_line(out, cap, "ARG"); return; }
    piece = reg_find(registry, id);
    if (piece == NULL) { err_line(out, cap, "NOT_FOUND"); return; }
    if (strcmp(dom_state(piece), "solved") == 0) { err_line(out, cap, "SOLVED"); return; }
    jrn_record(journal, registry);
    piece->hints++;
    snprintf(out, cap, "OK HINT id=%s slot=%d rot=%d hints=%d", id, piece->target_slot, piece->target_rot, piece->hints);
}

static void rollback_pieces(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap) {
    const char *keys[] = {"n"};
    int count = 0, remain;
    if (!lex_exact(parsed, keys, 1)) { err_line(out, cap, "SYNTAX"); return; }
    if (!lex_int(lex_get(parsed, "n"), 1, 100, &count)) { err_line(out, cap, "ARG"); return; }
    if (!jrn_can_rollback(journal, count)) { err_line(out, cap, "RANGE"); return; }
    remain = jrn_rollback(journal, registry, count);
    snprintf(out, cap, "OK ROLLBACK n=%d depth=%d pieces=%d", count, remain, reg_size(registry));
}

int ops_handle(const Parsed *parsed, Registry *registry, Journal *journal, char *out, size_t cap) {
    if (strcmp(parsed->cmd, "REGISTER") == 0) register_piece(parsed, registry, journal, out, cap);
    else if (strcmp(parsed->cmd, "PLACE") == 0) place_piece(parsed, registry, journal, out, cap);
    else if (strcmp(parsed->cmd, "ROTATE") == 0) rotate_piece(parsed, registry, journal, out, cap);
    else if (strcmp(parsed->cmd, "HINT") == 0) hint_piece(parsed, registry, journal, out, cap);
    else if (strcmp(parsed->cmd, "ROLLBACK") == 0) rollback_pieces(parsed, registry, journal, out, cap);
    else return 0;
    return 1;
}
