#include "common.hpp"
using namespace std;
using namespace engine;

namespace {

int compare_primary(const Piece &left, const Piece &right, SortField field) {
    if (field == SortField::Id) {
        return left.id == right.id ? 0 : (left.id < right.id ? -1 : 1);
    }
    if (field == SortField::X) {
        return left.x == right.x ? 0 : (left.x < right.x ? -1 : 1);
    }
    if (field == SortField::Y) {
        return left.y == right.y ? 0 : (left.y < right.y ? -1 : 1);
    }
    if (field == SortField::Value) {
        return left.value == right.value ? 0 : (left.value < right.value ? -1 : 1);
    }
    if (field == SortField::Cost) {
        return left.cost == right.cost ? 0 : (left.cost < right.cost ? -1 : 1);
    }
    if (field == SortField::Points) {
        const i64 a = points_for(left);
        const i64 b = points_for(right);
        return a == b ? 0 : (a < b ? -1 : 1);
    }
    return status_code(left.status) == status_code(right.status) ? 0
        : (status_code(left.status) < status_code(right.status) ? -1 : 1);
}

bool compare_pieces(const Piece *left, const Piece *right,
                    SortField field, bool descending) {
    const int primary = compare_primary(*left, *right, field);
    if (primary != 0) {
        return descending ? primary > 0 : primary < 0;
    }
    return left->id < right->id;
}

}  // namespace

QueryOptions engine::parse_query(const map<string, string> &args) {
    for (const auto &entry : args) {
        const string &key = entry.first;
        if (key != "kind" && key != "status" && key != "min_value" &&
            key != "sort" && key != "order" && key != "limit") {
            throw InputError("SYNTAX");
        }
    }
    QueryOptions options;
    const auto kind = args.find("kind");
    if (kind != args.end()) {
        string upper = kind->second;
        transform(upper.begin(), upper.end(), upper.begin(),
                  [](unsigned char c) { return static_cast<char>(toupper(c)); });
        if (upper != "ANY") {
            options.kind_any = false;
            options.kind = parse_kind_text(kind->second);
        }
    }
    const auto status = args.find("status");
    if (status != args.end()) {
        string upper = status->second;
        transform(upper.begin(), upper.end(), upper.begin(),
                  [](unsigned char c) { return static_cast<char>(toupper(c)); });
        if (upper == "ANY") {
            options.status_any = true;
        } else if (upper == "STAGED") {
            options.status_any = false;
            options.status = Status::Staged;
        } else if (upper == "PLAYED") {
            options.status_any = false;
            options.status = Status::Played;
        } else {
            throw InputError("BOUNDS");
        }
    }
    if (args.count("min_value")) {
        options.min_value = int_arg(args, "min_value", 0, 999);
    }
    string field = "id";
    if (args.count("sort")) {
        field = args.at("sort");
        transform(field.begin(), field.end(), field.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
    }
    if (field == "id") {
        options.field = SortField::Id;
    } else if (field == "x") {
        options.field = SortField::X;
    } else if (field == "y") {
        options.field = SortField::Y;
    } else if (field == "value") {
        options.field = SortField::Value;
    } else if (field == "cost") {
        options.field = SortField::Cost;
    } else if (field == "points") {
        options.field = SortField::Points;
    } else if (field == "status") {
        options.field = SortField::Status;
    } else {
        throw InputError("BOUNDS");
    }
    string order = "asc";
    if (args.count("order")) {
        order = args.at("order");
        transform(order.begin(), order.end(), order.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
    }
    if (order != "asc" && order != "desc") {
        throw InputError("BOUNDS");
    }
    options.descending = order == "desc";
    if (args.count("limit")) {
        options.limit = static_cast<int>(int_arg(args, "limit", 0, 1000));
    }
    return options;
}

vector<const Piece *> engine::run_query(
    const Registry &registry,
    const map<string, string> &args) {
    const QueryOptions options = parse_query(args);
    vector<const Piece *> selected;
    for (const Piece &piece : registry.all()) {
        if (!options.kind_any && piece.kind != options.kind) {
            continue;
        }
        if (!options.status_any && piece.status != options.status) {
            continue;
        }
        if (static_cast<i64>(piece.value) < options.min_value) {
            continue;
        }
        selected.push_back(&piece);
    }
    sort(selected.begin(), selected.end(),
         [&options](const Piece *a, const Piece *b) {
             return compare_pieces(a, b, options.field, options.descending);
         });
    if (options.limit >= 0 && static_cast<int>(selected.size()) > options.limit) {
        selected.resize(static_cast<size_t>(options.limit));
    }
    return selected;
}
