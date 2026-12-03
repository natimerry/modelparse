
#include <objects/FPackageFileSummarry.h>
#include <dwhbll/files/parse_utils.h>
#include <dwhbll/sanify/types.h>
#include <dwhbll/console/logging.h>

using namespace dwhbll::sanify;

modelparse::objects::FGenerationInfo::FGenerationInfo(std::span<u8>& data)
    : export_count(static_cast<i32>(dwhbll::files::read_u32_le(data))),
      name_count(static_cast<i32>(dwhbll::files::read_u32_le(data))),
      net_object_count(0)
{
    dwhbll::console::trace("[FGenerationInfo] status {}",*this);
}
