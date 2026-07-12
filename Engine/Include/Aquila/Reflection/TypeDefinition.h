#ifndef AQUILA_TYPE_DEFINITION_H
#define AQUILA_TYPE_DEFINITION_H

#include "Aquila/Reflection/TypeInfo.h"
#include <concepts>

namespace Aquila::Reflection {

template <typename T> struct TypeDefinition;

template <typename T>
concept HasValidTypeDefinition = requires(TypeInfo& ti) {
    { TypeDefinition<T>::name } -> std::convertible_to<std::string> ;
    { TypeDefinition<T>::define(ti) } -> std::same_as<void> ;
};
}
#endif
