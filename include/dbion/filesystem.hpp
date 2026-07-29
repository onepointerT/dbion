
#pragma once

#include <filesystem>
#include <list>
#include <string>
#include <utility>

namespace dbion {
namespace filesystem {


class PathLike
    :   public std::string_view
{
public:
    PathLike( const std::string pstr );

    operator std::string() const;
    operator std::filesystem::path() const;

    PathLike& operator/( const std::string pstr );

    const std::string extension() const;
    const std::string basename() const;
    const std::string dirname() const;
    const std::string prefix() const;
};


class Directory
    :   public PathLike
{
public:
    Directory( const std::string path );
    Directory( const Directory& dir );

    typedef typename std::pair< std::string, bool > dircontent_t;
    typedef typename std::list< dircontent_t > dircontent_list_t;

    dircontent_list_t& walk() const;
    dircontent_list_t& walk_recursively( const short mlevel = 1 
                            , const std::string fname_contains = ""
    );

    dircontent_list_t& content;

    dircontent_list_t& files() const;
    dircontent_list_t& directories() const;
    dircontent_list_t& filesByExtension( const std::string extstr ) const;
};


} // namespace filesystem
} // namespace dbion