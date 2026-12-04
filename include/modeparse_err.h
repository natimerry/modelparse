#pragma once

namespace modelparse::error {
enum class Errors {
  FILE_NOT_FOUND,
  PARSING_ERROR,
  FILE_READ_ERROR,
  UNSUPPORTED_FORMAT,
};

}
