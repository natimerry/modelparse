#pragma once

#include <concepts>
#include <ranges>
#include <span>
#include <vector>

#include <dwhbll/stl_ext/result.h>
#include <modeparse_err.h>
#include <versions/FCustomVersion.h>


enum class ECustomVersionSerializationFormat {
    Unknown,
    Guids,
    Enums,
    Optimized,

    Latest = Optimized // should be changed
};

namespace modelparse::serialisation {
    struct FCustomVersionContainer {
    public:
        std::vector<FCustomVersion> versions;

        FCustomVersionContainer() = default;

        template<std::ranges::input_range R>
            requires std::convertible_to<
                std::ranges::range_reference_t<R>,
                FCustomVersion>
        explicit FCustomVersionContainer(R &&range)
            : versions(std::from_range, range) {
        }

        [[nodiscard]] static dwhbll::stl_ext::Result<FCustomVersionContainer, error::Errors> from_bytes(
            std::span<dwhbll::sanify::u8> &bytes, ECustomVersionSerializationFormat format);
    };
}
