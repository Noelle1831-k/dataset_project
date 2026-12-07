#include "common.h"

static void ops_args_error(OutBuf *out) {
    out_line(out, "ERR SYNTAX args");
}

static void ops_field_error(OutBuf *out, const char *field) {
    out_line(out, "ERR BAD_ARG %s", field);
}

void ops_register(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                  OutBuf *out) {
    if (argc != 3) {
        ops_args_error(out);
        return;
    }
    const char *pid = tokens[1];
    const char *flair = tokens[2];
    if (!lex_valid_id(pid)) {
        ops_field_error(out, "pid");
        return;
    }
    if (!lex_valid_id(flair)) {
        ops_field_error(out, "flair");
        return;
    }
    if (reg_find_player(&eng->registry, pid) != NULL) {
        out_line(out, "ERR DUP_PLAYER %s", pid);
        return;
    }
    if (eng->registry.player_count >= P161_MAX_PLAYERS) {
        out_line(out, "ERR FULL players");
        return;
    }
    jrn_capture(&eng->journal, &eng->registry);
    Player player = dom_make_player(pid, flair);
    reg_add_player(&eng->registry, &player);
    out_line(out, "OK REGISTER pid=%s flair=%s balance=%lld", pid, flair,
             (long long)P161_INITIAL_BALANCE);
}

void ops_post(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
              OutBuf *out) {
    if (argc != 7) {
        ops_args_error(out);
        return;
    }
    const char *lid = tokens[1];
    const char *seller = tokens[2];
    const char *item = tokens[3];
    const char *cat = tokens[4];
    if (!lex_valid_id(lid)) {
        ops_field_error(out, "lid");
        return;
    }
    if (!lex_valid_id(seller)) {
        ops_field_error(out, "seller");
        return;
    }
    if (!lex_valid_id(item)) {
        ops_field_error(out, "item");
        return;
    }
    if (!lex_valid_id(cat)) {
        ops_field_error(out, "cat");
        return;
    }
    int64_t qty = 0;
    int64_t price = 0;
    if (lex_decode_uint(tokens[5], 1, P161_MAX_QTY, &qty) != ST_OK) {
        ops_field_error(out, "qty");
        return;
    }
    if (lex_decode_uint(tokens[6], 1, P161_MAX_PRICE, &price) != ST_OK) {
        ops_field_error(out, "price");
        return;
    }
    if (reg_find_player(&eng->registry, seller) == NULL) {
        out_line(out, "ERR NO_PLAYER %s", seller);
        return;
    }
    if (reg_find_listing(&eng->registry, lid) != NULL) {
        out_line(out, "ERR DUP_LISTING %s", lid);
        return;
    }
    if (eng->registry.listing_count >= P161_MAX_LISTINGS) {
        out_line(out, "ERR FULL listings");
        return;
    }
    jrn_capture(&eng->journal, &eng->registry);
    Listing listing = dom_make_listing(lid, seller, item, cat, qty, price);
    reg_add_listing(&eng->registry, &listing);
    out_line(out, "OK POST lid=%s seller=%s item=%s cat=%s qty=%lld price=%lld",
             lid, seller, item, cat, (long long)qty, (long long)price);
}

void ops_buy(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
             OutBuf *out) {
    if (argc != 4) {
        ops_args_error(out);
        return;
    }
    const char *lid = tokens[1];
    const char *buyer = tokens[2];
    if (!lex_valid_id(lid)) {
        ops_field_error(out, "lid");
        return;
    }
    if (!lex_valid_id(buyer)) {
        ops_field_error(out, "buyer");
        return;
    }
    int64_t qty = 0;
    if (lex_decode_uint(tokens[3], 1, P161_MAX_QTY, &qty) != ST_OK) {
        ops_field_error(out, "qty");
        return;
    }
    Listing *listing = reg_find_listing(&eng->registry, lid);
    if (listing == NULL) {
        out_line(out, "ERR NO_LISTING %s", lid);
        return;
    }
    Player *payer = reg_find_player(&eng->registry, buyer);
    if (payer == NULL) {
        out_line(out, "ERR NO_PLAYER %s", buyer);
        return;
    }
    if (strcmp(listing->seller, buyer) == 0) {
        out_line(out, "ERR SELF_TRADE %s", lid);
        return;
    }
    if (qty > listing->qty) {
        out_line(out, "ERR QTY_SHORT avail=%lld", (long long)listing->qty);
        return;
    }
    int64_t cost = dom_trade_cost(listing->price, qty);
    if (payer->balance < cost) {
        out_line(out, "ERR FUNDS need=%lld have=%lld", (long long)cost,
                 (long long)payer->balance);
        return;
    }
    jrn_capture(&eng->journal, &eng->registry);
    int64_t fee = dom_trade_fee(cost);
    int64_t net = cost - fee;
    payer->balance -= cost;
    Player *seller = reg_find_player(&eng->registry, listing->seller);
    seller->balance += net;
    listing->qty -= qty;
    int64_t left = listing->qty;
    eng->registry.counter.trades += 1;
    eng->registry.counter.gmv += cost;
    eng->registry.counter.fees += fee;
    if (left == 0) {
        reg_drop_listing(&eng->registry, lid);
    }
    met_render_trade(out, lid, qty, cost, fee, net, payer->balance, left);
}

void ops_remove(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                OutBuf *out) {
    if (argc != 3) {
        ops_args_error(out);
        return;
    }
    const char *lid = tokens[1];
    const char *seller = tokens[2];
    if (!lex_valid_id(lid)) {
        ops_field_error(out, "lid");
        return;
    }
    if (!lex_valid_id(seller)) {
        ops_field_error(out, "seller");
        return;
    }
    Listing *listing = reg_find_listing(&eng->registry, lid);
    if (listing == NULL) {
        out_line(out, "ERR NO_LISTING %s", lid);
        return;
    }
    if (strcmp(listing->seller, seller) != 0) {
        out_line(out, "ERR NOT_OWNER %s", lid);
        return;
    }
    jrn_capture(&eng->journal, &eng->registry);
    int64_t qty = listing->qty;
    reg_drop_listing(&eng->registry, lid);
    eng->registry.counter.removed += 1;
    met_render_remove(out, lid, qty);
}

void ops_rate(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
              OutBuf *out) {
    if (argc != 3) {
        ops_args_error(out);
        return;
    }
    const char *pid = tokens[1];
    if (!lex_valid_id(pid)) {
        ops_field_error(out, "pid");
        return;
    }
    int64_t score = 0;
    if (lex_decode_uint(tokens[2], P161_RATING_MIN, P161_RATING_MAX,
                        &score) != ST_OK) {
        ops_field_error(out, "score");
        return;
    }
    Player *player = reg_find_player(&eng->registry, pid);
    if (player == NULL) {
        out_line(out, "ERR NO_PLAYER %s", pid);
        return;
    }
    jrn_capture(&eng->journal, &eng->registry);
    player->rating_sum += score;
    player->rating_count += 1;
    int64_t mean = met_rating_bps(player->rating_sum, player->rating_count);
    met_render_rate(out, pid, score, player->rating_count, mean);
}

void ops_filter(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                OutBuf *out) {
    if (argc != 3 && argc != 4) {
        ops_args_error(out);
        return;
    }
    const char *cat = tokens[1];
    int64_t limit = P161_FILTER_DEFAULT_LIMIT;
    if (argc == 4) {
        if (lex_decode_uint(tokens[3], 1, P161_FILTER_MAX_LIMIT,
                            &limit) != ST_OK) {
            ops_field_error(out, "limit");
            return;
        }
    }
    if (strcmp(cat, "*") != 0 && !lex_valid_id(cat)) {
        ops_field_error(out, "cat");
        return;
    }
    int64_t max_price = 0;
    if (lex_decode_uint(tokens[2], 0, P161_MAX_PRICE, &max_price) != ST_OK) {
        ops_field_error(out, "price");
        return;
    }
    SearchRow rows[P161_FILTER_MAX_LIMIT];
    int64_t total = 0;
    int emitted = srch_query(&eng->registry, cat, max_price, limit, rows, &total);
    met_render_filter(out, rows, emitted, total);
}

void ops_rollback(Engine *eng, char tokens[][P161_TOKEN_MAX], int argc,
                  OutBuf *out) {
    if (argc != 2) {
        ops_args_error(out);
        return;
    }
    int64_t steps = 0;
    if (lex_decode_uint(tokens[1], 1, 100000, &steps) != ST_OK) {
        ops_field_error(out, "steps");
        return;
    }
    if (!jrn_can_replay(&eng->journal, steps)) {
        out_line(out, "ERR EMPTY depth=%d", jrn_depth(&eng->journal));
        return;
    }
    bool ok = false;
    int depth = jrn_rollback(&eng->journal, &eng->registry, steps, &ok);
    if (!ok) {
        out_line(out, "ERR EMPTY depth=%d", jrn_depth(&eng->journal));
        return;
    }
    out_line(out, "OK ROLLBACK applied=%lld depth=%d", (long long)steps, depth);
}
