
#pragma once

#include "cpptable.hpp"
#include "json_template.hpp"

#include <string>


namespace dbion {


class GenericStringRecord
    :   public dscpp::TableElementBase
{};


class Record
    :   public dscpp::Table< GenericStringRecord >::Named
{};


namespace definitions {


template< const char* name >
class GenericType
    :   public JsonObjectView
    ,   public JsonSerializableObject
{
public:
    static JsonTemplate& type_tmpl;
    static GenericType<name>& get_new();
};


} // namespace definitions
} // namespace dbion