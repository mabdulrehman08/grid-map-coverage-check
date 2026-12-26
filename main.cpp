#include <grid_map_core/GridMap.hpp>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using grid_map::GridMap;
using grid_map::Position;

enum class Sample { missing, uncertain, usable };

Sample classify(const GridMap& map, const Position& position) {
    grid_map::Index index;
    if (!map.getIndex(position, index) || !map.isValid(index)) {
        return Sample::missing;
    }
    const float variance = map.at("variance", index);
    return variance >= 0.0f && variance <= 0.04f
        ? Sample::usable : Sample::uncertain;
}

void expect(const GridMap& map, const Position& position, Sample expected,
            const char* description) {
    if (classify(map, position) != expected) {
        throw std::runtime_error(description);
    }
    std::cout << "PASS " << description << '\n';
}

int main() {
    GridMap map({"elevation", "variance"});
    map.setGeometry(grid_map::Length(4.0, 4.0), 1.0);
    map.setBasicLayers({"elevation", "variance"});
    map["elevation"].setZero();
    map["variance"].setConstant(0.01f);
    const Position overlap(0.5, 0.5);
    const Position uncertain(-0.5, 0.5);
    const Position missing(-0.5, -0.5);
    map.atPosition("variance", uncertain) = 0.20f;
    map.atPosition("variance", missing) = std::numeric_limits<float>::quiet_NaN();

    expect(map, overlap, Sample::usable, "finite low variance");
    expect(map, uncertain, Sample::uncertain, "finite high variance");
    expect(map, missing, Sample::missing, "missing variance layer sample");
    if (!map.move(Position(1.0, 0.0))) {
        throw std::runtime_error("map did not move");
    }
    expect(map, overlap, Sample::usable, "overlap retains usable sample");
    expect(map, uncertain, Sample::uncertain, "overlap retains high variance");
    expect(map, Position(2.5, 0.5), Sample::missing, "newly exposed cell invalidated");
    expect(map, Position(-1.5, 0.5), Sample::missing, "old cell outside shifted map");
}
