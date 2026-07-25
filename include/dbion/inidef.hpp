

#pragma once

#include "ini.hpp"

#include <string>

namespace dbion {
namespace definitions {


class IniDefinition
    :   public inicpp::Ini
{
public:
    std::string section_name;

    IniDefinition( const std::string section_name );
};


} // namespace definitions
} // namespace dbion