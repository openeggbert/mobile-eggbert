#include "Microsoft/Xna/Framework/TitleContainer.hpp"

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>

#include "CNA/Internal/TitlePath.hpp"
#include "System/IO/FileNotFoundException.hpp"
#include "System/IO/MemoryStream.hpp"

namespace Microsoft::Xna::Framework
{
    std::unique_ptr<System::IO::Stream> TitleContainer::OpenStream(const std::string& name)
    {
        const std::string path = CNA::Internal::TitlePath(name);

        std::size_t size = 0;
        const std::unique_ptr<void, decltype(&SDL_free)> data(SDL_LoadFile(path.c_str(), &size), SDL_free);
        if (!data)
        {
            throw System::IO::FileNotFoundException("Could not open the file '" + path + "'.");
        }

        return std::make_unique<System::IO::MemoryStream>(static_cast<const SharpRuntime::bytecs*>(data.get()),
                                                          static_cast<SharpRuntime::intcs>(size));
    }
}
