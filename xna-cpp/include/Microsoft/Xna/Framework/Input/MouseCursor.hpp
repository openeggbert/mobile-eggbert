#pragma once

namespace Microsoft::Xna::Framework::Input
{
    /**
     * @brief Mouse cursor image. A MonoGame extension; only the system arrow is supported.
     */
    class MouseCursor
    {
    public:
        [[nodiscard]] static constexpr MouseCursor getArrowProperty() { return {}; }
    };
}
