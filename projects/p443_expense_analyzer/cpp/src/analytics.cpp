#include "app.hpp"

using namespace std;

static string num(long long v) {
    stringstream ss;
    ss << v;
    return ss.str();
}

Header buildReport(const vector<Row> &rows, long long total) {
    Header h;
    h.total = total;
    h.categories = (int)rows.size();
    h.over = 0;
    for (size_t i = 0; i < rows.size(); i++) {
        if (rows[i].spend > rows[i].budget) {
            h.over++;
        }
    }
    h.avg = 0;
    if (h.categories > 0) {
        h.avg = total / (long long)h.categories;
    }
    return h;
}

long long basisPoints(long long part, long long whole) {
    if (whole <= 0) {
        return 0;
    }
    if (part <= 0) {
        return 0;
    }
    return (part * 10000LL) / whole;
}

string adviceCode(long long spend, long long budget) {
    if (budget <= 0) {
        if (spend > 0) {
            return "OVER";
        }
        return "OK";
    }
    if (spend > budget) {
        return "OVER";
    }
    if (spend * 10LL >= budget * 9LL) {
        return "NEAR";
    }
    return "OK";
}

string formatHeader(const Header &h) {
    return "REPORT " + num(h.total) + " " + num(h.categories) + " " +
           num(h.over) + " " + num(h.avg);
}

string formatCat(const Row &row, long long total) {
    long long pct = basisPoints(row.spend, total);
    return "CAT " + row.name + " " + num(row.spend) + " " + num(row.budget) + " " +
           num(row.delta) + " " + num(pct);
}

vector<Row> underBudgetRows(const vector<Row> &rows) {
    vector<Row> out;
    for (size_t i = 0; i < rows.size(); i++) {
        if (rows[i].delta > 0) {
            out.push_back(rows[i]);
        }
    }
    return out;
}

string tipLine(const Row &row) {
    return "TIP " + row.name + " " + adviceCode(row.spend, row.budget);
}
