#pragma once

#include <filesystem>

namespace SharpRuntime::Storage
{
    /**
     * @brief Filesystem location of the application's persistent storage.
     */
    class StoragePaths
    {
    public:
        StoragePaths() = delete;

        /**
         * @brief Gets the isolated storage root, creating it if necessary.
         *
         * Defaults to @c .cna_isolated_storage in the working directory, or in
         * @c /save on Emscripten, where the application is expected to mount
         * IDBFS. The directory name is historical; it is kept so that existing
         * saved games are still found.
         */
        [[nodiscard]] static std::filesystem::path GetIsolatedStorageRoot();

        /**
         * @brief Replaces the default root.
         *
         * Needed on Android, where the working directory is not writable and
         * only the platform layer knows the application's private directory.
         *
         * @param root New root, or an empty path to restore the default.
         */
        static void SetIsolatedStorageRootOverride(const std::filesystem::path& root);
    };
}
