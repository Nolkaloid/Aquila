#ifndef AQUILA_TYPE_PROPERTY_H
#define AQUILA_TYPE_PROPERTY_H

#include "Aquila/Foundation/Defines.h"
#include "Aquila/Foundation/PrimitiveTypes.h"

namespace Aquila::Reflection {

class TypeInfo;
class TypeSystem;
class Function {};

class Property {
  public:
	enum class Flags : uint32 { None = 0, ReadOnly = BIT(0) };

	struct Metadata {
		std::string m_description;
		void *m_extra = nullptr;
	};

  private:
	std::string m_name;
	std::unique_ptr<Metadata> m_metadata;

	TypeInfo *const m_type;

	Function m_getter;
	Function m_setter;

	Flags m_flags = Flags::None;

  public:
	AQUILA_NONCOPYABLE(Property);
	AQUILA_NONMOVEABLE(Property);

	// Property(const Type &t, const std::string &name, const std::string &description, const Function &getter,
	// 		 const Function &setter)
	// 	: m_name(name), m_metadata(std::make_unique<Metadata>()), m_type(&t), getter(getter), setter(setter) {
	// 	m_metadata->description = description;
	// }

	// Property(const Type &t, const std::string &name, const std::string &description, const Function &getter)
	// 	: m_name(name), m_metadata(std::make_unique<Metadata>()), m_type(&t), getter(getter), flags(Flags::READONLY) {
	// 	m_metadata->description = description;
	// }

	[[nodiscard]] const std::string &name() const { return m_name; }
	[[nodiscard]] const std::string &description() const { return m_metadata->m_description; }
	[[nodiscard]] const Metadata &metatadata() const { return *m_metadata; }
	[[nodiscard]] const Flags &flags() const { return m_flags; }
	[[nodiscard]] const TypeInfo &type() const { return *m_type; }

	// template <typename T> [[nodiscard]] T GetOnBase(void *instance) const { return m_getter.Call<T>(instance); }

	// [[nodiscard]] std::any GetOnBase(void *object) const { return m_getter.Call(object); }

	// template <typename T> void SetOnBase(void *object, T value) const { setter.Call<void>(object, value); }
};
} // namespace Aquila::Reflection
#endif
