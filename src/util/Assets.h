#pragma once

#include <string>

inline std::string asset(const std::string &rel)
{
  return std::string(ASSET_DIR) + rel;
}
