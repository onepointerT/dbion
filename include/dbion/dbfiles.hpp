
#pragma once

#include "filesystem.hpp"
#include "inidef.hpp"
#include "rootdir.hpp"

namespace dbion {
namespace db {


class Files
    :   public dbion::filesystem::Directory
{
public:
    const dbion::filesystem::RootDir& root;
    const dbion::definitions::IniDefinition& table_ini;
    const dbion::definitions::IniDefinition& type_ini;

    Files( const dbion::filesystem::Directory& dir );
};


} // namespace db
} // namespace dbion
