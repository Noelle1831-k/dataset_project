"""Stateful trading operations, policy rules and rollback orchestration."""

import domain
import lexer
import metrics
import search


class OperationEngine:
    def __init__(self, registry, journal):
        self.reg = registry
        self.journal = journal

    def _commit(self):
        self.journal.capture(self.reg)

    def register(self, toks):
        if len(toks) != 3:
            return ["ERR SYNTAX args"]
        pid, flair = toks[1], toks[2]
        if not lexer.is_valid_id(pid):
            return ["ERR BAD_ARG pid"]
        if not lexer.is_valid_id(flair):
            return ["ERR BAD_ARG flair"]
        if self.reg.player(pid) is not None:
            return ["ERR DUP_PLAYER " + pid]
        if self.reg.player_count() >= domain.MAX_PLAYERS:
            return ["ERR FULL players"]
        self._commit()
        self.reg.add_player(domain.make_player(pid, flair))
        return ["OK REGISTER pid=%s flair=%s balance=%d"
                % (pid, flair, domain.INITIAL_BALANCE)]

    def post(self, toks):
        if len(toks) != 7:
            return ["ERR SYNTAX args"]
        lid, seller, item, cat = toks[1], toks[2], toks[3], toks[4]
        fields = (("lid", lid), ("seller", seller), ("item", item), ("cat", cat))
        for name, value in fields:
            if not lexer.is_valid_id(value):
                return ["ERR BAD_ARG " + name]
        qty = lexer.parse_uint(toks[5], 1, domain.MAX_QTY)
        price = lexer.parse_uint(toks[6], 1, domain.MAX_PRICE)
        if qty is None:
            return ["ERR BAD_ARG qty"]
        if price is None:
            return ["ERR BAD_ARG price"]
        if self.reg.player(seller) is None:
            return ["ERR NO_PLAYER " + seller]
        if self.reg.listing(lid) is not None:
            return ["ERR DUP_LISTING " + lid]
        if self.reg.listing_count() >= domain.MAX_LISTINGS:
            return ["ERR FULL listings"]
        self._commit()
        self.reg.add_listing(domain.make_listing(lid, seller, item, cat, qty, price))
        return ["OK POST lid=%s seller=%s item=%s cat=%s qty=%d price=%d"
                % (lid, seller, item, cat, qty, price)]

    def buy(self, toks):
        if len(toks) != 4:
            return ["ERR SYNTAX args"]
        lid, buyer = toks[1], toks[2]
        if not lexer.is_valid_id(lid):
            return ["ERR BAD_ARG lid"]
        if not lexer.is_valid_id(buyer):
            return ["ERR BAD_ARG buyer"]
        qty = lexer.parse_uint(toks[3], 1, domain.MAX_QTY)
        if qty is None:
            return ["ERR BAD_ARG qty"]
        listing = self.reg.listing(lid)
        if listing is None:
            return ["ERR NO_LISTING " + lid]
        player = self.reg.player(buyer)
        if player is None:
            return ["ERR NO_PLAYER " + buyer]
        if listing["seller"] == buyer:
            return ["ERR SELF_TRADE " + lid]
        if qty > listing["qty"]:
            return ["ERR QTY_SHORT avail=%d" % listing["qty"]]
        cost = domain.trade_cost(listing["price"], qty)
        if player["balance"] < cost:
            return ["ERR FUNDS need=%d have=%d" % (cost, player["balance"])]
        self._commit()
        fee = domain.trade_fee(cost)
        net = cost - fee
        player["balance"] -= cost
        seller = self.reg.player(listing["seller"])
        seller["balance"] += net
        listing["qty"] -= qty
        left = listing["qty"]
        self.reg.counter["trades"] += 1
        self.reg.counter["gmv"] += cost
        self.reg.counter["fees"] += fee
        if left == 0:
            self.reg.drop_listing(lid)
        return [metrics.render_trade(lid, qty, cost, fee, net,
                                     player["balance"], left)]

    def remove(self, toks):
        if len(toks) != 3:
            return ["ERR SYNTAX args"]
        lid, seller = toks[1], toks[2]
        if not lexer.is_valid_id(lid):
            return ["ERR BAD_ARG lid"]
        if not lexer.is_valid_id(seller):
            return ["ERR BAD_ARG seller"]
        listing = self.reg.listing(lid)
        if listing is None:
            return ["ERR NO_LISTING " + lid]
        if listing["seller"] != seller:
            return ["ERR NOT_OWNER " + lid]
        self._commit()
        qty = listing["qty"]
        self.reg.drop_listing(lid)
        self.reg.counter["removed"] += 1
        return [metrics.render_remove(lid, qty)]

    def rate(self, toks):
        if len(toks) != 3:
            return ["ERR SYNTAX args"]
        pid = toks[1]
        if not lexer.is_valid_id(pid):
            return ["ERR BAD_ARG pid"]
        score = lexer.parse_uint(toks[2], domain.RATING_MIN, domain.RATING_MAX)
        if score is None:
            return ["ERR BAD_ARG score"]
        player = self.reg.player(pid)
        if player is None:
            return ["ERR NO_PLAYER " + pid]
        self._commit()
        player["rating_sum"] += score
        player["rating_count"] += 1
        mean = metrics.rating_bps(player["rating_sum"], player["rating_count"])
        return [metrics.render_rate(pid, score, player["rating_count"], mean)]

    def filter_board(self, toks):
        if len(toks) == 3:
            cat, price_tok, limit = toks[1], toks[2], domain.FILTER_DEFAULT_LIMIT
        elif len(toks) == 4:
            cat, price_tok = toks[1], toks[2]
            limit = lexer.parse_uint(toks[3], 1, domain.FILTER_MAX_LIMIT)
            if limit is None:
                return ["ERR BAD_ARG limit"]
        else:
            return ["ERR SYNTAX args"]
        if cat != "*" and not lexer.is_valid_id(cat):
            return ["ERR BAD_ARG cat"]
        max_price = lexer.parse_uint(price_tok, 0, domain.MAX_PRICE)
        if max_price is None:
            return ["ERR BAD_ARG price"]
        rows, total = search.query_board(self.reg, cat, max_price, limit)
        return metrics.render_filter(rows, total)

    def rollback(self, toks):
        if len(toks) != 2:
            return ["ERR SYNTAX args"]
        steps = lexer.parse_uint(toks[1], 1, 100000)
        if steps is None:
            return ["ERR BAD_ARG steps"]
        depth, err = self.journal.rollback(self.reg, steps)
        if err is not None:
            return [err]
        return ["OK ROLLBACK applied=%d depth=%d" % (steps, depth)]
