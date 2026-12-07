#include "common.hpp"

namespace engine {
using namespace std;

namespace {

vector<string> bad_args() {
    return vector<string>{"ERR SYNTAX args"};
}

vector<string> field_error(const string &field) {
    return vector<string>{"ERR BAD_ARG " + field};
}

}  // namespace

vector<string> ops_register(Engine &eng, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return bad_args();
    }
    const string &pid = tokens[1];
    const string &flair = tokens[2];
    if (!lex_valid_id(pid)) {
        return field_error("pid");
    }
    if (!lex_valid_id(flair)) {
        return field_error("flair");
    }
    if (reg_player(eng.registry, pid) != nullptr) {
        return vector<string>{"ERR DUP_PLAYER " + pid};
    }
    if (reg_player_count(eng.registry) >= MAX_PLAYERS) {
        return vector<string>{"ERR FULL players"};
    }
    jrn_capture(eng.journal, eng.registry);
    reg_add_player(eng.registry, dom_make_player(pid, flair));
    return vector<string>{"OK REGISTER pid=" + pid + " flair=" + flair +
                          " balance=" + to_string(INITIAL_BALANCE)};
}

vector<string> ops_post(Engine &eng, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return bad_args();
    }
    const string &lid = tokens[1];
    const string &seller = tokens[2];
    const string &item = tokens[3];
    const string &cat = tokens[4];
    if (!lex_valid_id(lid)) {
        return field_error("lid");
    }
    if (!lex_valid_id(seller)) {
        return field_error("seller");
    }
    if (!lex_valid_id(item)) {
        return field_error("item");
    }
    if (!lex_valid_id(cat)) {
        return field_error("cat");
    }
    i64 qty = 0;
    i64 price = 0;
    if (lex_decode_uint(tokens[5], 1, MAX_QTY, qty) != Status::Ok) {
        return field_error("qty");
    }
    if (lex_decode_uint(tokens[6], 1, MAX_PRICE, price) != Status::Ok) {
        return field_error("price");
    }
    if (reg_player(eng.registry, seller) == nullptr) {
        return vector<string>{"ERR NO_PLAYER " + seller};
    }
    if (reg_listing(eng.registry, lid) != nullptr) {
        return vector<string>{"ERR DUP_LISTING " + lid};
    }
    if (reg_listing_count(eng.registry) >= MAX_LISTINGS) {
        return vector<string>{"ERR FULL listings"};
    }
    jrn_capture(eng.journal, eng.registry);
    reg_add_listing(eng.registry,
                    dom_make_listing(lid, seller, item, cat, qty, price));
    return vector<string>{"OK POST lid=" + lid + " seller=" + seller +
                          " item=" + item + " cat=" + cat + " qty=" +
                          to_string(qty) + " price=" + to_string(price)};
}

vector<string> ops_buy(Engine &eng, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return bad_args();
    }
    const string &lid = tokens[1];
    const string &buyer = tokens[2];
    if (!lex_valid_id(lid)) {
        return field_error("lid");
    }
    if (!lex_valid_id(buyer)) {
        return field_error("buyer");
    }
    i64 qty = 0;
    if (lex_decode_uint(tokens[3], 1, MAX_QTY, qty) != Status::Ok) {
        return field_error("qty");
    }
    Listing *listing = reg_listing(eng.registry, lid);
    if (listing == nullptr) {
        return vector<string>{"ERR NO_LISTING " + lid};
    }
    Player *payer = reg_player(eng.registry, buyer);
    if (payer == nullptr) {
        return vector<string>{"ERR NO_PLAYER " + buyer};
    }
    if (listing->seller == buyer) {
        return vector<string>{"ERR SELF_TRADE " + lid};
    }
    if (qty > listing->qty) {
        return vector<string>{"ERR QTY_SHORT avail=" + to_string(listing->qty)};
    }
    i64 cost = dom_trade_cost(listing->price, qty);
    if (payer->balance < cost) {
        return vector<string>{"ERR FUNDS need=" + to_string(cost) +
                              " have=" + to_string(payer->balance)};
    }
    jrn_capture(eng.journal, eng.registry);
    i64 fee = dom_trade_fee(cost);
    i64 net = cost - fee;
    payer->balance -= cost;
    reg_player(eng.registry, listing->seller)->balance += net;
    listing->qty -= qty;
    i64 left = listing->qty;
    eng.registry.counter.trades += 1;
    eng.registry.counter.gmv += cost;
    eng.registry.counter.fees += fee;
    if (left == 0) {
        reg_drop_listing(eng.registry, lid);
    }
    return vector<string>{met_render_trade(lid, qty, cost, fee, net,
                                           payer->balance, left)};
}

vector<string> ops_remove(Engine &eng, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return bad_args();
    }
    const string &lid = tokens[1];
    const string &seller = tokens[2];
    if (!lex_valid_id(lid)) {
        return field_error("lid");
    }
    if (!lex_valid_id(seller)) {
        return field_error("seller");
    }
    Listing *listing = reg_listing(eng.registry, lid);
    if (listing == nullptr) {
        return vector<string>{"ERR NO_LISTING " + lid};
    }
    if (listing->seller != seller) {
        return vector<string>{"ERR NOT_OWNER " + lid};
    }
    jrn_capture(eng.journal, eng.registry);
    i64 qty = listing->qty;
    reg_drop_listing(eng.registry, lid);
    eng.registry.counter.removed += 1;
    return vector<string>{met_render_remove(lid, qty)};
}

vector<string> ops_rate(Engine &eng, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return bad_args();
    }
    const string &pid = tokens[1];
    if (!lex_valid_id(pid)) {
        return field_error("pid");
    }
    i64 score = 0;
    if (lex_decode_uint(tokens[2], RATING_MIN, RATING_MAX, score) != Status::Ok) {
        return field_error("score");
    }
    Player *player = reg_player(eng.registry, pid);
    if (player == nullptr) {
        return vector<string>{"ERR NO_PLAYER " + pid};
    }
    jrn_capture(eng.journal, eng.registry);
    player->rating_sum += score;
    player->rating_count += 1;
    i64 mean = met_rating_bps(player->rating_sum, player->rating_count);
    return vector<string>{met_render_rate(pid, score, player->rating_count, mean)};
}

vector<string> ops_filter(Engine &eng, const vector<string> &tokens) {
    i64 limit = FILTER_DEFAULT_LIMIT;
    if (tokens.size() != 3 && tokens.size() != 4) {
        return bad_args();
    }
    const string &cat = tokens[1];
    const string &price_token = tokens[2];
    if (tokens.size() == 4) {
        if (lex_decode_uint(tokens[3], 1, FILTER_MAX_LIMIT, limit) != Status::Ok) {
            return field_error("limit");
        }
    }
    if (cat != "*" && !lex_valid_id(cat)) {
        return field_error("cat");
    }
    i64 max_price = 0;
    if (lex_decode_uint(price_token, 0, MAX_PRICE, max_price) != Status::Ok) {
        return field_error("price");
    }
    size_t total = 0;
    vector<SearchRow> rows = srch_query(eng.registry, cat, max_price, limit, total);
    return met_render_filter(rows, total);
}

vector<string> ops_rollback(Engine &eng, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return bad_args();
    }
    i64 steps = 0;
    if (lex_decode_uint(tokens[1], 1, 100000, steps) != Status::Ok) {
        return field_error("steps");
    }
    if (!jrn_can_replay(eng.journal, steps)) {
        return vector<string>{"ERR EMPTY depth=" + to_string(jrn_depth(eng.journal))};
    }
    bool ok = false;
    size_t depth = jrn_rollback(eng.journal, eng.registry, steps, ok);
    if (!ok) {
        return vector<string>{"ERR EMPTY depth=" + to_string(jrn_depth(eng.journal))};
    }
    return vector<string>{"OK ROLLBACK applied=" + to_string(steps) +
                          " depth=" + to_string(depth)};
}

}  // namespace engine
