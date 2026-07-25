
#include "filesystem.hpp"

#include <algorithm>
#include <ranges>


namespace dbion {
namespace filesystem {


PathLike::PathLike( const std::string pstr )
    :   std::string_view( pstr )
{}



PathLike::operator std::string() const {
    return this->data();
}


PathLike::operator std::filesystem::path() const {
    return *new std::filesystem::path( this->data() );
}



PathLike& PathLike::operator/( const std::string pstr ) {
    std::string_view sv = this->data() + '/' + pstr;
    this->swap( sv );
    return *this;
}



const std::string PathLike::extension() const {
    const size_t pos = this->find_last_of( '.' );
    if ( pos != this->npos ) {
        return this->substr( pos ).data();
    }
    return "";
}


const std::string PathLike::basename() const {
    const size_t pos = this->find_last_of( '/' );
    if ( pos != this->npos && pos < this->length() - 1 ) {
        return this->substr( pos + 1 ).data();
    } else if ( pos != this->npos ) {
        const  size_t pos_before = this->rfind( '/', pos - 1 );
        if ( pos_before != this->npos ) return this->substr( pos_before + 1, pos - pos_before ).data();
        return this->substr( 0, pos ).data();
    } return "";
}


const std::string PathLike::dirname() const {
    size_t pos = this->find_last_of( '/' );
    if ( pos != this->npos && pos == this->length() - 1 )
        pos = this->rfind( '/', pos - 1 );
    if ( pos == this->npos ) return "";
    size_t pos_dirname_start = this->rfind( '/', pos - 1 );
    if ( pos_dirname_start == this->npos )
        return this->substr( 0, pos ).data();
    return this->substr( pos_dirname_start + 1, pos - pos_dirname_start + 1 ).data();
}


const std::string PathLike::prefix() const {
    const std::string extstr = this->extension();
    if ( extstr.length() == 0 ) return this->data();
    const size_t pos_ext = this->find_last_of( extstr );
    if ( pos_ext == this->npos ) return this->data();
    return this->substr( 0, pos_ext - 1 ).data();
}



Directory::Directory( const std::string path )
    :   PathLike( path )
    ,   content( this->walk() )
{}



    
Directory::dircontent_list_t& Directory::walk() const {
    dircontent_list_t& dcl = *new dircontent_list_t();

    std::filesystem::path p = (std::filesystem::path) *this;
    if ( ! std::filesystem::is_directory(p) ) return dcl;

    std::filesystem::directory_iterator di{p};
    while ( ! di._At_end() ) {
        std::filesystem::directory_entry dir_entry = *di;
        dircontent_t& dc 
            = *new dircontent_t{ dir_entry.path().string(), ! std::filesystem::is_directory(dir_entry) };
        dcl.push_front( dc );
    }

    return dcl;
}



Directory::dircontent_list_t& Directory::files() const {
    dircontent_list_t& fls = *new dircontent_list_t();
    for ( dircontent_t dc : this->content ) {
        if ( dc.second ) fls.push_front( dc );
    }
    return fls;
}


Directory::dircontent_list_t& Directory::directories() const {
    dircontent_list_t& dirs = *new dircontent_list_t();
    for ( dircontent_t dc : this->content ) {
        if ( ! dc.second ) dirs.push_front( dc );
    }
    return dirs;    
}


Directory::dircontent_list_t& Directory::filesByExtension( const std::string extstr ) const {
    dircontent_list_t& fls = this->files();
    dircontent_list_t& fls_extmatches = *new dircontent_list_t();
    for ( dircontent_t dc : fls ) {
        if ( dc.first.find(extstr) != dc.first.npos ) fls_extmatches.push_front( dc );
    }
    return fls_extmatches;
}



} // namespace filesystem
} // namespace dbion