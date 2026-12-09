// clang-format off
#include "raylib-cpp.hpp"
#include "raylib-assert.h"
// clang-format on
#include <string>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
    TraceLog(LOG_INFO, "---------------------");
    TraceLog(LOG_INFO, "TEST: raylib-cpp test");

    // Get a path to where the executable is so file loading is relative.
    std::string path = "";
    if (argc > 0) {
        path = GetDirectoryPath(argv[0]);
    }

    // Vector
    {
        raylib::Vector2 position(50, 100);
        AssertEqual(position.GetX(), position.x);
        position.x = 150;
        AssertEqual(position.GetX(), 150);
        position.SetX(300);
        AssertEqual(position.GetX(), 300);

        raylib::Vector2 speed(10, 10);
        position += speed;
        AssertEqual(position.x, 310);
        AssertEqual(raylib::Window::IsReady(), false);

        raylib::Vector2 size{50, 100};
        raylib::Vector2 halfsize = size / 2.0f;

        AssertEqual(size.x, 50);
        AssertEqual(size.y, 100);
        AssertEqual(halfsize.x, 25);
        AssertEqual(halfsize.y, 50);

        raylib::Vector2 doublesize = size * 2.0f;
        AssertEqual(size.x, 50);
        AssertEqual(doublesize.x, 100);

        const raylib::Vector2 zero2d;
        AssertEqual(zero2d.x, 0);
        AssertEqual(zero2d.y, 0);

        const raylib::Vector3 zero3d;
        AssertEqual(zero3d.x, 0);
        AssertEqual(zero3d.y, 0);
        AssertEqual(zero3d.z, 0);

        const raylib::Vector4 zero4d;
        AssertEqual(zero4d.x, 0);
        AssertEqual(zero4d.y, 0);
        AssertEqual(zero4d.z, 0);
        AssertEqual(zero4d.w, 0);
    }

    // Color
    {
        raylib::Color color = RED;
        AssertEqual(color.ToInt(), ::ColorToInt(RED));
        color = RAYWHITE;
        ::Color raylibColor = RAYWHITE;
        AssertEqual(color.r, raylibColor.r);
    }

    // Math
    {
        raylib::Vector2 direction(50, 50);
        raylib::Vector2 newDirection = direction.Rotate(30);
        AssertEqual((int)newDirection.x, 57);
    }

    // Image
    {
        // Loading
        raylib::Image image(path + "/resources/feynman.png");
        Assert(image.IsValid());

        // Chaining
        image.Crop(100, 100).Resize(50, 50);
        AssertEqual(image.GetWidth(), 50);
        AssertEqual(image.GetHeight(), 50);
    }

    // Keyboard
    {
        AssertNot(raylib::Keyboard::IsKeyPressed(KEY_MINUS));
    }

    // raylib::LoadDirectoryFiles()
    {
        std::vector<std::string> files = raylib::LoadDirectoryFiles(::GetWorkingDirectory());
        Assert(files.size() > 3);
    }

    // raylib::TextReplace()
    {
        std::string input = "Hello World!";
        std::string output = raylib::TextReplace(input, "World", "Moon");
        AssertEqual(output, "Hello Moon!");
    }

    // raylib::TextInsert()
    {
        std::string input = "Hello World!";
        std::string output = raylib::TextInsert(input, "Good!", 0);
        // raylib 6.1 fixes a TextInsert() bug that dropped the text before the insert position.
#if RAYLIB_VERSION_MAJOR == 6 && RAYLIB_VERSION_MINOR == 0
        AssertEqual(output, "Good! World!");
#else
        AssertEqual(output, "Good!Hello World!");
#endif
    }

    // raylib::TextSubtext()
    {
        std::string input = "Hello World!";
        std::string output = raylib::TextSubtext(input, 6, 5);
        AssertEqual(output, "World");
    }

    // TextSplit
    {
        std::vector<std::string> output = raylib::TextSplit("Hello|How|Are|You", '|');
        AssertEqual(output.size(), 4);
        AssertEqual(output[1], "How");
    }

    // raylib::GetCodepointCount() and raylib::LoadCodepoints()
    {
        // ASCII text has one codepoint per byte.
        std::string ascii = "Hello";
        AssertEqual(raylib::GetCodepointCount(ascii), 5);

        std::vector<int> asciiCodepoints = raylib::LoadCodepoints(ascii);
        AssertEqual(static_cast<int>(asciiCodepoints.size()), raylib::GetCodepointCount(ascii));
        AssertEqual(asciiCodepoints[0], static_cast<int>('H'));
        AssertEqual(asciiCodepoints[4], static_cast<int>('o'));

        // Multi-byte UTF-8 text holds fewer codepoints than bytes: "a", U+00E9 and U+20AC.
        std::string utf8 = "a\xC3\xA9\xE2\x82\xAC";
        AssertEqual(static_cast<int>(utf8.size()), 6);
        AssertEqual(raylib::GetCodepointCount(utf8), 3);

        std::vector<int> utf8Codepoints = raylib::LoadCodepoints(utf8);
        AssertEqual(static_cast<int>(utf8Codepoints.size()), raylib::GetCodepointCount(utf8));
        AssertEqual(utf8Codepoints[0], 0x61);
        AssertEqual(utf8Codepoints[1], 0xE9);
        AssertEqual(utf8Codepoints[2], 0x20AC);

        // An empty string holds no codepoints.
        AssertEqual(raylib::GetCodepointCount(""), 0);
        AssertEqual(static_cast<int>(raylib::LoadCodepoints("").size()), 0);
    }

    // Wave
    {
        raylib::Wave wave(path + "/resources/weird.wav");
        Assert(wave.IsValid(), "Expected wave to be loaded correctly");
    }

    // RaylibException
    {
        bool passed = false;
        try {
            raylib::Texture texture("notfound.png");
        } catch (raylib::RaylibException& error) {
            error.TraceLog(LOG_INFO);
            passed = true;
        }
        Assert(passed, "Expected to have a RaylibException to be thrown");
    }

    // AutomationEventList
    {
        raylib::AutomationEventList list;
        Assert(list.IsValid(), "Expected empty automation event list to be valid");
        AssertEqual(list.GetCount(), 0);
        Assert(list.GetCapacity() > 0, "Expected automation event list to have capacity");

        raylib::AutomationEventList moved;
        moved = std::move(list);
        Assert(moved.IsValid(), "Expected moved automation event list to be valid");
        AssertNot(list.IsValid(), "Expected moved-from automation event list to be invalid");

        // raylib returns an empty list when the file is missing.
        bool threw = false;
        try {
            raylib::AutomationEventList missing("notfound.rae");
            Assert(missing.IsValid(), "Expected missing file to give an empty list");
            AssertEqual(missing.GetCount(), 0);
        } catch (raylib::RaylibException& error) {
            error.TraceLog(LOG_INFO);
            threw = true;
        }
        AssertNot(threw, "Expected no RaylibException for a missing automation file");

        moved.Unload();
        AssertNot(moved.IsValid(), "Expected unloaded automation event list to be invalid");
    }

    // Load FileData
    {
        raylib::FileData file(path + "/resources/weird.wav");
        Assert(file.GetBytesRead() > 0, "Expected file to be loaded correctly");
    }

    // Load FileText
    {
        raylib::FileText text(path + "/resources/lorem.txt");
        Assert(text.GetLength() > 0, "Expected file to be loaded correctly");
        AssertEqual(text.ToString().substr(0, 5), "Lorem");
    }

    // ModelAnimation
    {
        std::string animFile = path + "/resources/guyanim.iqm";
        int count = raylib::ModelAnimation::LoadCount(animFile);
        AssertGreater(count, 0);

        {
            // The vector going out of scope must unload each animation without freeing the vector's storage.
            std::vector<raylib::ModelAnimation> anims = raylib::ModelAnimation::Load(animFile);
            AssertEqual(static_cast<int>(anims.size()), count);
            AssertGreater(anims[0].GetKeyframeCount(), 0);
            AssertNotNull(anims[0].GetKeyframePoses());

            anims[0].Unload();
            AssertNull(anims[0].GetKeyframePoses());
            AssertEqual(anims[0].GetKeyframeCount(), 0);
        }

        {
            raylib::ModelAnimation anim = raylib::ModelAnimation::Load(animFile, 0);
            AssertGreater(anim.GetKeyframeCount(), 0);
            AssertNotNull(anim.GetKeyframePoses());

            raylib::ModelAnimation moved(std::move(anim));
            AssertNull(anim.GetKeyframePoses());
            AssertEqual(anim.GetKeyframeCount(), 0);
            AssertNotNull(moved.GetKeyframePoses());
        }
    }

    // BoundingBox
    {
        ::Vector3 min = {1, 2, 3};
        ::Vector3 max = {4, 5, 6};
        raylib::BoundingBox boundingBox(min, max);
        raylib::Vector3 newMin = boundingBox.GetMin();
        raylib::Vector3 newMax = boundingBox.GetMax();

        AssertEqual(newMin.GetX(), min.x);
        AssertEqual(newMin.GetY(), min.y);
        AssertEqual(newMin.GetZ(), min.z);

        AssertEqual(newMax.GetX(), max.x);
        AssertEqual(newMax.GetY(), max.y);
        AssertEqual(newMax.GetZ(), max.z);

        boundingBox.SetMin({9, 8, 7});
        AssertEqual(boundingBox.GetMin(), (raylib::Vector3{9, 8, 7}));
    }

    // Model Unload resets all fields (CPU-only data, no meshes, so no GPU calls)
    {
        raylib::ModelUnmanaged model;
        model.meshes = static_cast<::Mesh*>(MemAlloc(sizeof(::Mesh)));
        model.meshMaterial = static_cast<int*>(MemAlloc(sizeof(int)));
        model.skeleton.boneCount = 1;
        model.skeleton.bones = static_cast<::BoneInfo*>(MemAlloc(sizeof(::BoneInfo)));
        model.skeleton.bindPose = static_cast<::Transform*>(MemAlloc(sizeof(::Transform)));
        model.currentPose = static_cast<::Transform*>(MemAlloc(sizeof(::Transform)));
        model.boneMatrices = static_cast<::Matrix*>(MemAlloc(sizeof(::Matrix)));

        model.Unload();
        Assert(model.meshes == nullptr, "Expected meshes to be null after Unload");
        Assert(model.materials == nullptr, "Expected materials to be null after Unload");
        Assert(model.meshMaterial == nullptr, "Expected meshMaterial to be null after Unload");
        Assert(model.skeleton.bones == nullptr, "Expected bones to be null after Unload");
        Assert(model.skeleton.bindPose == nullptr, "Expected bindPose to be null after Unload");
        Assert(model.currentPose == nullptr, "Expected currentPose to be null after Unload");
        Assert(model.boneMatrices == nullptr, "Expected boneMatrices to be null after Unload");
        AssertEqual(model.meshCount, 0);
        AssertEqual(model.materialCount, 0);
        AssertEqual(model.skeleton.boneCount, 0u);

        // Unloading twice is a no-op.
        model.Unload();
    }

    // Model move leaves the moved-from Model empty
    {
        raylib::Model source(::Model{});
        source.meshes = static_cast<::Mesh*>(MemAlloc(sizeof(::Mesh)));
        source.meshMaterial = static_cast<int*>(MemAlloc(sizeof(int)));
        source.boneMatrices = static_cast<::Matrix*>(MemAlloc(sizeof(::Matrix)));

        raylib::Model target(std::move(source));
        Assert(source.meshes == nullptr, "Expected moved-from meshes to be null");
        Assert(source.meshMaterial == nullptr, "Expected moved-from meshMaterial to be null");
        Assert(source.boneMatrices == nullptr, "Expected moved-from boneMatrices to be null");
        Assert(target.meshes != nullptr, "Expected moved-to meshes to be set");
    }

    TraceLog(LOG_INFO, "TEST: raylib-cpp test");
    TraceLog(LOG_INFO, "---------------------");
    return 0;
}
