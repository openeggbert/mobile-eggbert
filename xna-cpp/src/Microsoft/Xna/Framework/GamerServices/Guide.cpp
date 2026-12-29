#include "Microsoft/Xna/Framework/GamerServices/Guide.hpp"

#include "CNA/Logger.hpp"

namespace Microsoft::Xna::Framework::GamerServices
{
    void Guide::ShowMarketplace(PlayerIndex)
    {
        CNA::Logger::Warn("The marketplace is not available.");
    }
}
