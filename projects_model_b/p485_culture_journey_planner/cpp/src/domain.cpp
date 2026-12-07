#include "common.hpp"
using namespace std;
namespace engine {
const vector<string> &categories() {
    static const vector<string> names = {"museum", "landmark", "festival", "gallery", "heritage"};
    return names;
}
bool isCategory(const string &value) {
    return find(categories().begin(), categories().end(), value) != categories().end();
}
bool buildSite(const string &sid, const string &country, const string &city,
               const string &category, i64 rating, i64 cost, Site &out) {
    if (!isCategory(category) || rating < 0 || rating > 100 || cost < 0 || cost > 1000000) {
        return false;
    }
    out = Site{sid, country, city, category, rating, cost};
    return true;
}
i64 scoreFor(const Site &site) {
    return site.rating * 100 + (1000000 - site.cost) / 1000;
}
string siteLine(const Site &site) {
    return site.sid + " " + site.country + " " + site.city + " " + site.category + " " +
           to_string(site.rating) + " " + to_string(site.cost);
}
string canonicalSite(const Site &site) {
    return "SITE id=" + site.sid + " country=" + site.country + " city=" + site.city +
           " category=" + site.category + " rating=" + to_string(site.rating) +
           " cost=" + to_string(site.cost) + " score=" + to_string(scoreFor(site));
}
string statusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::BadField: return "BAD_FIELD";
        case Status::BadCategory: return "BAD_CATEGORY";
        case Status::DupId: return "DUP_ID";
        case Status::Range: return "RANGE";
        case Status::BadFilter: return "BAD_FILTER";
        case Status::Unknown: return "UNKNOWN";
        default: return "OK";
    }
}
}
