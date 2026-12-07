"""Statistical rollups in basis points and canonical output formatters."""


def rating_bps(total, count):
    # Floor of the non-negative mean expressed in basis points.
    if count is None or count <= 0:
        return 0
    return total * 10000 // count


def render_filter(rows, total):
    lines = ["OK FILTER count=%d total=%d" % (len(rows), total)]
    for row in rows:
        listing = row["listing"]
        lines.append("ROW lid=%s item=%s seller=%s price=%d qty=%d rating=%d"
                     % (listing["id"], listing["item"], listing["seller"],
                        listing["price"], listing["qty"], row["rating"]))
    return lines


def render_trade(lid, qty, cost, fee, net, balance, left):
    return ("OK TRADE lid=%s qty=%d cost=%d fee=%d net=%d "
            "buyer_balance=%d left=%d"
            % (lid, qty, cost, fee, net, balance, left))


def render_remove(lid, qty):
    return "OK REMOVE lid=%s qty=%d" % (lid, qty)


def render_rate(pid, score, count, mean_bps):
    return "OK RATE pid=%s score=%d count=%d mean_bps=%d" % (
        pid, score, count, mean_bps)
