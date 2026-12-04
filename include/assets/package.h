

#pragma once

#include <dwhbll/sanify/types.h>
#include <dwhbll/stl_ext/option.h>
#include <dwhbll/stl_ext/result.h>
#include <modeparse_err.h>
#include <memory>
#include <span>
#include <string>
#include <filesystem>

using namespace dwhbll::sanify;

namespace modelparse::assets {

struct Package {
public:
  // Read a pair of name.<uasset,uexp,ubulk etc
  Package(std::string name) : name(name) {}


  // try loading an asset from filesystem
  [[nodiscard]] static auto open(std::filesystem::path path)
      -> Result<Package, error::Errors>;

  [[nodiscard]] auto from_bytes(Option<std::span<u8>> ubulk,
                                     Option<std::span<u8>> uexp,
                                     Option<std::span<u8>> uasset)
      -> Result<Package, modelparse::error::Errors>;

private:
  struct MappedFiles;

  std::string name;
  std::shared_ptr<MappedFiles> mapped_files;
  Option<std::span<u8>> ubulk;
  Option<std::span<u8>> uexp;
  Option<std::span<u8>> uasset;
};

} // namespace modelparse::assets
