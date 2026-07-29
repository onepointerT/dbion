
#pragma once

#include "inidef.hpp"
#include "root.hpp"

#include <map>


namespace dbion {
namespace filesystem {


class RootDir final
    :   public dbion::Root
{
public:
    typedef typename std::map< dbion::filesystem::PathLike
                             , dbion::definitions::IniDefinition*
                    > inidef_list_t;
    
    const dbion::filesystem::Directory& dir;
    const inidef_list_t& defs;

    static inidef_list_t& findDefinitions( const dbion::filesystem::Directory& dir );

    RootDir( const std::string path );
};


} // namespace filesystem
} // namespace dbion