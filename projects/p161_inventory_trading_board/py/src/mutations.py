"""Validated state transitions for listings, trades, and ratings."""

from parser import bounded, valid_word
from store import Listing

MAX_PRICE = 1000000000
MAX_QTY = 1000000000


def add_listing(board, history, args):
    if len(args) != 6:
        return "ERR ARG"
    item_id, owner, name, price_token, qty_token, category = args
    if not valid_word(item_id) or not valid_word(owner):
        return "ERR ARG"
    if not valid_word(name) or not valid_word(category):
        return "ERR ARG"
    price = bounded(price_token, 0, MAX_PRICE)
    qty = bounded(qty_token, 1, MAX_QTY)
    if price is None or qty is None:
        return "ERR ARG"
    if board.get_listing(item_id) is not None:
        return "ERR EXISTS"
    history.record(board)
    board.ensure_player(owner)
    board.add_listing(Listing(item_id, owner, name, category, price, qty))
    return "OK ADD " + item_id


def update_listing(board, history, args):
    if len(args) != 3:
        return "ERR ARG"
    item_id = args[0]
    price = bounded(args[1], 0, MAX_PRICE)
    qty = bounded(args[2], 0, MAX_QTY)
    if not valid_word(item_id) or price is None or qty is None:
        return "ERR ARG"
    listing = board.get_listing(item_id)
    if listing is None:
        return "ERR NOT_FOUND"
    history.record(board)
    listing.price = price
    listing.qty = qty
    return "OK UPDATE " + item_id


def delete_listing(board, history, args):
    if len(args) != 1:
        return "ERR ARG"
    item_id = args[0]
    if not valid_word(item_id):
        return "ERR ARG"
    if board.get_listing(item_id) is None:
        return "ERR NOT_FOUND"
    history.record(board)
    board.remove_listing(item_id)
    return "OK DEL " + item_id


def buy_listing(board, history, args):
    if len(args) != 3:
        return "ERR ARG"
    item_id, buyer_id, qty_token = args
    qty = bounded(qty_token, 1, MAX_QTY)
    if not valid_word(item_id) or not valid_word(buyer_id) or qty is None:
        return "ERR ARG"
    listing = board.get_listing(item_id)
    if listing is None:
        return "ERR NOT_FOUND"
    if not listing.active():
        return "ERR QTY"
    if qty > listing.qty:
        return "ERR QTY"
    if buyer_id == listing.owner:
        return "ERR SELF"
    buyer = board.players.get(buyer_id)
    if buyer is None:
        buyer_gold = board.start_gold
    else:
        buyer_gold = buyer.gold
    total = listing.price * qty
    if total > buyer_gold:
        return "ERR GOLD"
    history.record(board)
    if buyer is None:
        buyer = board.ensure_player(buyer_id)
    seller = board.ensure_player(listing.owner)
    buyer.gold -= total
    buyer.spent += total
    buyer.trades += 1
    seller.gold += total
    seller.revenue += total
    seller.trades += 1
    listing.qty -= qty
    board.trade_count += 1
    board.volume += total
    board.next_trade += 1
    return "OK BUY %s %d %d %d" % (item_id, qty, total, buyer.gold)


def rate_player(board, history, args):
    if len(args) != 2:
        return "ERR ARG"
    player_id = args[0]
    score = bounded(args[1], 1, 5)
    if not valid_word(player_id) or score is None:
        return "ERR ARG"
    player = board.players.get(player_id)
    if player is None:
        return "ERR NOT_FOUND"
    history.record(board)
    player.rating_sum += score
    player.rating_count += 1
    return "OK RATE %s %d" % (player_id, player.avg_x100())
