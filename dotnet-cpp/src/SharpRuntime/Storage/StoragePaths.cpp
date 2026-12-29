#include "SharpRuntime/Storage/StoragePaths.hpp"

namespace SharpRuntime::Storage
{
    namespace
    {
        std::filesystem::path& RootOverride()
        {
            static std::filesystem::path root;
            return root;
        }
    }

    std::filesystem::path StoragePaths::GetIsolatedStorageRoot()
    {
        std::filesystem::path root = RootOverride();
        if (root.empty())
        {
#if defined(__EMSCRIPTEN__)
            root = std::filesystem::path("/save") / ".cna_isolated_storage";
#else
            root = std::filesystem::current_path() / ".cna_isolated_storage";
#endif
        }
        std::filesystem::create_directories(root);
        return root;
    }

    void StoragePaths::SetIsolatedStorageRootOverride(const std::filesystem::path& root)
    {
        RootOverride() = root;
    }
}
