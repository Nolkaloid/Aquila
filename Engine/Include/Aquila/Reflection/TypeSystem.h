#ifndef AQUILA_TYPE_SYSTEM_H
#define AQUILA_TYPE_SYSTEM_H

#include "Aquila/Foundation/Defines.h"
#include "Aquila/Reflection/TypeInfo.h"

#include <ranges>

namespace Aquila::Reflection {
class TypeSystem {
  private:
	// True if is currently in the middle of registring a type;
	static inline bool is_being_mutated = false;
	static std::unordered_map<std::string, TypeInfo> s_registry;
	static inline std::recursive_mutex s_registry_mutex;

	//TypeSystem is a static class and thus cannot be created;
	TypeSystem() = delete;

  public:
	class MutationHandle;
	friend MutationHandle;

	template <typename T>
		requires(!std::is_pointer_v<T> && !std::is_reference_v<T>)
	static void register_type(MutationHandle &mutation_passkey);

	static void validate();
	static MutationHandle get_mutation_handle();

	template <typename T>
		requires(!std::is_pointer_v<T> && !std::is_reference_v<T>)
	static bool type_exists() {
	    static bool exists = false;
		if (is_being_mutated && !exists) {
			exists = true;
			return false;
        }
		return exists;
	}

	template <typename T>
		requires(!std::is_pointer_v<T> && !std::is_reference_v<T>)
	static const TypeInfo &get_type();

	template <typename T>
		requires(!std::is_pointer_v<T> && !std::is_reference_v<T>)
	static TypeInfo &get_type_mutable();

	static auto types() { return std::views::values(s_registry); }

	class MutationHandle {
	  private:
		friend TypeSystem;
		MutationHandle() = default;

	  public:
		AQUILA_NONCOPYABLE(MutationHandle);
		AQUILA_NONMOVEABLE(MutationHandle);

		~MutationHandle() { TypeSystem::validate(); };
	};
};

} // namespace Aquila::Reflection
#endif
