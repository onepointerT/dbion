cmake_minimum_required( VERSION 3.28 )


project( dbion LANGUAGES CXX C )

set( PROJECT_NAME dbion )
set( PROJECT_BRIEF "A database with higher efficiency basing on multivariate files." )
set( PROJECT_VERSION "0.1.0" )

set( CMAKE_C_STANDARD 23 )
set( CMAKE_CXX_STANDARD 23 )

if( UNIX )
    add_definitions( -fpermissive )
endif()

include_directories( ${PROJECT_SOURCE_DIR}/include )
include_directories( ${PROJECT_SOURCE_DIR}/include/dbion )

add_subdirectory( lib/jsoncpp )
#add_subdirectory( lib/inicpp )

include_directories( lib/jsoncpp/include )
include_directories( lib/jsoncpp/lib/inicpp/include )

file( GLOB DBION_SRCFILES src/*.cpp src/*.c )
add_library( dbion STATIC ${DBION_SRCFILES} )
target_link_libraries( dbion jsoncpp inicpp )

set( ENABLE_DOC_dbion TRUE )
if( ENABLE_DOC_dbion )
	find_package(Doxygen)
	if(DOXYGEN_FOUND)
		message("-- Enabled doc_dbion target for make")
        # CMAKE_CURRENT_SOURCE_DIR is where the last call to CMake's project was,
        # CMAKE_CURRENT_BINARY_DIR is where the build of the binaries is performed
		configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
		add_custom_target(doc_dbion ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} COdcgpaiENT "Generating documentation with Doxygen")
	endif()
endif()