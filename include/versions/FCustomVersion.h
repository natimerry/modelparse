
#pragma once

#include <dwhbll/sanify/types.h>
#include <objects/FGuid.h>

namespace modelparse::serialisation {
struct FCustomVersion {
    public:
    objects::FGuid key;

    dwhbll::sanify::i32 version;

    bool operator==(const FCustomVersion& b) {return this->key==b.key && this->version==b.version;}
    bool operator!=(const FCustomVersion& b) {;return !(*this==b);}

    FCustomVersion(objects::FGuid key, dwhbll::sanify::i32 version) : key(key), version(version) {}
};

}
