#pragma once

#include <utility>
#include <vector>

#include "Microsoft/Xna/Framework/Input/Touch/TouchLocation.hpp"
#include "SharpRuntime/SharpRuntimeHelper.hpp"

namespace Microsoft::Xna::Framework::Input::Touch
{
    /**
     * @brief Snapshot of all touches.
     */
    class TouchCollection
    {
    public:
        TouchCollection() = default;
        explicit TouchCollection(std::vector<TouchLocation> touches) : touches_(std::move(touches)) {}

        [[nodiscard]] SharpRuntime::intcs getCountProperty() const
        {
            return static_cast<SharpRuntime::intcs>(touches_.size());
        }

        [[nodiscard]] auto begin() const { return touches_.begin(); }
        [[nodiscard]] auto end() const { return touches_.end(); }

    private:
        std::vector<TouchLocation> touches_;
    };
}
