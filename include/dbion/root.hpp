
#pragma once

#include "filesystem.hpp"

#include <list>
#include <map>
#include <string>


namespace dbion {


using table_directory_t = filesystem::Directory;
using table_directories_t = std::list< table_directory_t* >;
using table_list_t = std::map< std::string, table_directory_t* >;


class Root {
public:
    static table_list_t& tables;

    static table_directories_t& parseContent( const dbion::filesystem::Directory::dircontent_list_t& rootdir_content );
    static table_list_t& makeTableList( const dbion::table_directories_t& tbl_dirs );

    Root( const std::string path );
};


} // namespace dbion