#include "Microsoft/Xna/Framework/Content/ContentManager.hpp"

namespace Microsoft::Xna::Framework::Content
{
    std::string ContentManager::GetPath(const std::string& assetName, const std::string& extension) const
    {
        std::string path = rootDirectory_.empty() ? assetName : rootDirectory_ + "/" + assetName;
        if (!path.ends_with(extension))
        {
            path += extension;
        }
        CNA::Logger::Debug("Loading asset: " + path);
        return path;
    }
}
