#include <versions/FCustomVersionContainer.h>
#include <versions/FCustomVersion.h>
#include <dwhbll/files/parse_utils.h>
#include <dwhbll/sanify/types.h>
#include <dwhbll/stl_ext/try.h>

#include <utility>

#include <dwhbll/meta/clone.h>

namespace modelparse::error {
    enum class Errors;
}


namespace modelparse::serialisation {
    struct FCustomVersionContainer;
    using dwhbll::files::read_u32_le;
    using namespace dwhbll::sanify;
    using namespace dwhbll::stl_ext;

    dwhbll::stl_ext::Result<FCustomVersionContainer, error::Errors> FCustomVersionContainer::from_bytes(
        std::span<dwhbll::sanify::u8> &bytes, ECustomVersionSerializationFormat format) {
        if (format == ECustomVersionSerializationFormat::Guids || format == ECustomVersionSerializationFormat::Enums) {
            return Err(error::Errors::UNSUPPORTED_FORMAT);
        }

        // should be unlikely
        if (format != ECustomVersionSerializationFormat::Optimized) {
            return Err(error::Errors::UNSUPPORTED_FORMAT);
        }

        if (bytes.size() < sizeof(i32)) {
            return Err(error::Errors::PARSING_ERROR);
        }

        FCustomVersionContainer constructor;
        const auto count = static_cast<i32>(read_u32_le(bytes));
        if (count <= 0) {
            return Ok(std::move(constructor));
        }

        constructor.versions.reserve(count);

        for (int i = 0; i < count; i++) {
            // read the first key
            auto key = TRY(objects::FGuid::from_bytes(bytes));
            auto version = static_cast<i32>(read_u32_le(bytes));
            constructor.versions.emplace_back(key,version);
        }

        return Ok(std::move(constructor));
    }
} // namespace modelparse::serialisation
