#ifndef AQUILA_TYPE_INFO_H
#define AQUILA_TYPE_INFO_H

#include <string>
#include <string_view>
#include <unordered_map>

#include "Aquila/Reflection/TypeUtils.h"
#include "Aquila/Reflection/Property.h"

namespace Aquila::Reflection {
using namespace TypeUtils;

class Method {};

class TypeInfo {
	friend class TypeSystem;

  private:
	std::string m_name;
	std::unordered_map<std::string, Property> m_properties;
	std::unordered_map<std::string, Method> m_methods;

	bool is_resolved() const;

  public:
	std::string_view name() const { return m_name; }

	/** Register a property with a getter & setter */
	template <auto Getter, auto Setter>
		requires IsGetter<Getter> && IsSetter<Setter>
	void register_property(const std::string &name);

	/** Register a property with a getter only */
	template <auto Getter> void register_property(const std::string &name);
};

} // namespace Aquila::Reflection
#endif
