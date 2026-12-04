
#include <objects/FPackageFileSummarry.h>
#include <dwhbll/files/parse_utils.h>
#include <dwhbll/console/logging.h>
#include <dwhbll/sanify/types.h>

using namespace dwhbll::sanify;
using namespace dwhbll::stl_ext;

namespace modelparse::objects {

auto FGenerationInfo::from_bytes(std::span<u8>& data)
    -> Result<FGenerationInfo, error::Errors> {
    if (data.size() < 2 * sizeof(i32)) {
        return Err(error::Errors::PARSING_ERROR);
    }

    const FGenerationInfo info{
        static_cast<i32>(dwhbll::files::read_u32_le(data)),
        static_cast<i32>(dwhbll::files::read_u32_le(data)),
        0,
    };
    dwhbll::console::trace("[FGenerationInfo] status {}", info);
    return Ok(info);
}

} // namespace modelparse::objects
