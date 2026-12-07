#include "common.hpp"

namespace engine {
using namespace std;

i64 met_rating_bps(i64 total, i64 count) {
    // Floor of the non-negative mean expressed in basis points.
    if (count <= 0) {
        return 0;
    }
    return total * 10000 / count;
}

vector<string> met_render_filter(const vector<SearchRow> &rows, size_t total) {
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(rows.size()) +
                    " total=" + to_string(total));
    for (const SearchRow &row : rows) {
        const Listing &item = row.listing;
        lines.push_back("ROW lid=" + item.id + " item=" + item.item +
                        " seller=" + item.seller + " price=" +
                        to_string(item.price) + " qty=" + to_string(item.qty) +
                        " rating=" + to_string(row.rating));
    }
    return lines;
}

string met_render_trade(const string &lid, i64 qty, i64 cost, i64 fee,
                        i64 net, i64 balance, i64 left) {
    return "OK TRADE lid=" + lid + " qty=" + to_string(qty) + " cost=" +
           to_string(cost) + " fee=" + to_string(fee) + " net=" +
           to_string(net) + " buyer_balance=" + to_string(balance) +
           " left=" + to_string(left);
}

string met_render_remove(const string &lid, i64 qty) {
    return "OK REMOVE lid=" + lid + " qty=" + to_string(qty);
}

string met_render_rate(const string &pid, i64 score, int count, i64 mean) {
    return "OK RATE pid=" + pid + " score=" + to_string(score) + " count=" +
           to_string(count) + " mean_bps=" + to_string(mean);
}

}  // namespace engine
