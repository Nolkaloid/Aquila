#include "Aquila/Reflection/TypeSystem.h"
#include "Aquila/Reflection/TypeDefinition.h"

namespace Aquila::Reflection {
using MutationPass = TypeSystem::MutationHandle;

MutationPass TypeSystem::get_mutation_handle() {
	return {};
}

template <typename T>
	requires(!std::is_pointer_v<T> && !std::is_reference_v<T>)
void TypeSystem::register_type(MutationHandle &mutation_passkey) {
	static_assert(HasValidTypeDefinition<T>);

	const std::lock_guard<std::recursive_mutex> lock(s_registry_mutex);

	if (type_exists<T>()) {
        TypeInfo& type = get_type_mutable<T>();
		if (type.is_resolved()) {
			AQUILA_LOG_ERROR("Type {} is already registered", get_type<T>().name());
			return;
		}
		TypeDefinition<T>::define(type);
		return;
	} else {

	}

	// if (type_exists<T>() && get_type<T>().is_resolved()) {
	// 	s_registry

	// 		type = new Type(std::string(GetDeclaredTypeName<T>()));
	// }
	// if constexpr (std::is_fundamental_v<T>) {
	// 	type->kind = Kind::PRIMITIVE;
	// } else if constexpr (std::is_class_v<T>) {
	// 	type->kind = Kind::CLASS;
	// } else if constexpr (std::is_enum_v<T>) {
	// 	type->kind = Kind::ENUMERATION;
	// } else {
	// 	static_assert(true, "Type not suported, it is neither a primitive, nor a class or enum.");
	// }

	// s_registry.emplace(GetDeclaredTypeName<T>(), type);

	// Type::isRegistering = true;

	// if constexpr (TypeUtils::HasClassDefinition<T>) {
	// 	TypeDefinition<T>::RegisterProperties(*type);
	// 	TypeDefinition<T>::RegisterMethods(*type);

	// 	auto supertypes = TypeDefinition<T>::GetSuperTypes();
	// 	type->m_supertypes.insert(type->m_supertypes.end(), supertypes.begin(), supertypes.end());

	// } else if constexpr (TypeUtils::HasEnumerationDefinition<T>) {
	// 	TypeDefinition<T>::RegisterKeyValues(*type);
	// }

	// Type::isRegistering = false;

	// // The ideas here is to instanciate a StaticCaster method and store it as a method pointer
	// // so it can be used later without knowing about the used T.
	// type->PointerCast = StaticCaster<T>;

	// isTypeRegistered = true;
}

} // namespace Aquila::Reflection
