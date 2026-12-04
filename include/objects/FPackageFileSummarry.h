#pragma once

#include <span>

#include <dwhbll/sanify/types.h>
#include <dwhbll/stl_ext/result.h>
#include <modeparse_err.h>
#include <versions/ObjectVersion.h>

using namespace dwhbll::sanify;
namespace modelparse::objects {
struct FGenerationInfo {
public:
  const i32 export_count;
  const i32 name_count;
  const i32 net_object_count;

  [[nodiscard]] static auto from_bytes(std::span<u8>& data)
      -> dwhbll::stl_ext::Result<FGenerationInfo, error::Errors>;
};

struct FPackageFileSummarry {
    const u32 PACKAGE_FILE_TAG_ONE = 0x00656E6FU;  // SOD2
    const u32 PACKAGE_FILE_TAG_AE = 0x56DE5ECA;    // AshEchoes

public:
  const u32 PACKAGE_FILE_TAG = 0x9E2A83C1U;
  const u32 PACKAGE_FILE_TAG_SWAPPED = 0xC1832A9EU;
  const u32 PACKAGE_FILE_TAG_ACE7 = 0x37454341U; // ACE7
  const u32 PACKAGE_FILE_TAG_LOS = 0x180477E3;   // LineOfSight
  const u32 tag;

  versions::EUnrealEngineObjectLicenseeUEVersion FileVersionLicenseeUE;
  versions::FPackageFileVersion FileVersionUE;
  // versions::FCu
};

} // namespace modelparse::objects
