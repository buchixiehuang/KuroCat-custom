#pragma once

#include <filesystem>
#include <system_error>

namespace filetrash {

enum class DropRoute { Ignore, ImportSkin, Trash };

struct Point {
    float x;
    float y;
};

struct Rect {
    float left;
    float top;
    float right;
    float bottom;
};

inline DropRoute classifyDrop(bool overCan, bool isSkin) {
    if (overCan) return DropRoute::Trash;
    return isSkin ? DropRoute::ImportSkin : DropRoute::Ignore;
}

inline bool isSafeTrashTarget(const std::filesystem::path& path,
                              const std::filesystem::path& home) {
    if (path.empty() || !path.is_absolute()) return false;

    std::error_code ec;
    if (!std::filesystem::exists(path, ec) || ec) return false;

    const auto root = path.root_path();
    if (root.empty()) return false;
    ec.clear();
    if (std::filesystem::equivalent(path, root, ec) && !ec) return false;

    if (!home.empty()) {
        ec.clear();
        if (std::filesystem::equivalent(path, home, ec) && !ec) return false;
    }
    return true;
}

inline bool isTrashCanHit(float progress, Rect opening, Point point) {
    constexpr float kReachThreshold = 0.55f;
    constexpr float kHitMargin = 18.0f;
    if (progress < kReachThreshold || opening.right < opening.left || opening.bottom < opening.top) return false;
    return point.x >= opening.left - kHitMargin && point.x <= opening.right + kHitMargin
        && point.y >= opening.top - kHitMargin && point.y <= opening.bottom + kHitMargin;
}

} // namespace filetrash
