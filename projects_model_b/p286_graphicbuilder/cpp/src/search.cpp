#include "common.hpp"
using namespace std;
using namespace engine;

FilterResult engine::filterByKind(const Registry& repo, const string& kind, int limit) {
    FilterResult result;
    vector<Shape> shapes = repo.allShapes();
    for (const Shape& shape : shapes) {
        if (shape.kind != kind) continue;
        result.total += 1;
        if (static_cast<int>(result.lines.size()) < limit) {
            result.lines.push_back(shapeLine(shape));
        }
    }
    return result;
}

LeaderboardResult engine::selectLeaderboard(const Registry& repo, int count) {
    LeaderboardResult result;
    vector<Shape> shapes = repo.allShapes();
    sort(shapes.begin(), shapes.end(), [](const Shape& left, const Shape& right) {
        i64 leftArea = areaOf(left);
        i64 rightArea = areaOf(right);
        if (leftArea != rightArea) return leftArea > rightArea;
        if (left.fill != right.fill) return left.fill > right.fill;
        return left.id < right.id;
    });
    int limit = min(count, static_cast<int>(shapes.size()));
    for (int index = 0; index < limit; ++index) {
        const Shape& shape = shapes[static_cast<size_t>(index)];
        result.lines.push_back("RANK " + to_string(index + 1) + " id=" +
            to_string(shape.id) + " area=" + to_string(areaOf(shape)) +
            " fill=" + to_string(shape.fill));
    }
    result.selected = limit;
    return result;
}
