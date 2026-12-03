#include "dwhbll/console/logging.h"
#include <iostream>

#include <dwhbll/files/binary_file.h>
#include <dwhbll/files/parse_utils.h>
#include <assets/package.h>
#include <objects/FPackageFileSummarry.h>
#include <objects/FGuid.h>

auto main(int argc, char **argv) -> int {
    dwhbll::console::setLevel(dwhbll::console::Level::TRACE);
    std::filesystem::path x(argv[1]);
    auto package = modelparse::assets::Package::open(x).unwrap();

    dwhbll::files::binary_file y(x);
    auto data = y.get_file();
    modelparse::objects::FGenerationInfo file_summ(data);

    dwhbll::console::info("{}", file_summ);
    auto guid = modelparse::objects::FGuid::random();

    dwhbll::console::info("{:Short}", guid);
}
