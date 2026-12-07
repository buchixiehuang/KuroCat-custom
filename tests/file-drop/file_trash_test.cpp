#include <FileTrash.hpp>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main() {
    int failures = 0;
    auto check = [&](bool condition, const char* name) {
        if (!condition) {
            std::cerr << "FAIL: " << name << '\n';
            ++failures;
        }
    };

    using filetrash::DropRoute;
    check(filetrash::classifyDrop(true, true) == DropRoute::Trash,
          "an explicit can drop takes priority over skin import");
    check(filetrash::classifyDrop(true, false) == DropRoute::Trash,
          "an ordinary file dropped on the can is recycled");
    check(filetrash::classifyDrop(false, true) == DropRoute::ImportSkin,
          "a skin dropped outside the can keeps its existing import behavior");
    check(filetrash::classifyDrop(false, false) == DropRoute::Ignore,
          "an ordinary file dropped outside the can is ignored");

    const auto stamp = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    const fs::path testRoot = fs::temp_directory_path() / ("kurocat-file-trash-" + std::to_string(stamp));
    const fs::path home = testRoot / "home";
    const fs::path file = testRoot / "sample.txt";
    const fs::path folder = testRoot / "folder";
    fs::create_directories(home);
    fs::create_directories(folder);
    std::ofstream(file.string()) << "test";

    check(filetrash::isSafeTrashTarget(file, home), "an existing ordinary file is a safe target");
    check(filetrash::isSafeTrashTarget(folder, home), "an existing ordinary folder is a safe target");
    check(!filetrash::isSafeTrashTarget(fs::path{}, home), "an empty path is rejected");
    check(!filetrash::isSafeTrashTarget(fs::path("relative.txt"), home), "a relative path is rejected");
    check(!filetrash::isSafeTrashTarget(testRoot / "missing", home), "a missing path is rejected");
    check(!filetrash::isSafeTrashTarget(file.root_path(), home), "a filesystem root is rejected");
    check(!filetrash::isSafeTrashTarget(home, home), "the user's home directory is rejected");

    const filetrash::Rect opening{100.0f, 100.0f, 130.0f, 105.0f};
    check(!filetrash::isTrashCanHit(0.549f, opening, {115.0f, 102.0f}),
          "the can cannot receive a drop before it is extended");
    check(filetrash::isTrashCanHit(0.55f, opening, {115.0f, 102.0f}),
          "the can opening accepts a drop after the reach threshold");
    check(filetrash::isTrashCanHit(1.0f, opening, {148.0f, 102.0f}),
          "the opening has an 18-unit horizontal hit margin");
    check(!filetrash::isTrashCanHit(1.0f, opening, {148.1f, 102.0f}),
          "a point beyond the opening hit margin is rejected");
    check(!filetrash::isTrashCanHit(1.0f, opening, {115.0f, 124.0f}),
          "a point below the opening hit margin is rejected");

    std::error_code ignored;
    fs::remove_all(testRoot, ignored);
    if (failures) return 1;
    std::cout << "PASS: file-trash routing, safe paths, and opening hit test\n";
    return 0;
}
