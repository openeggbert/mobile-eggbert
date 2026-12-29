#pragma once

#include <utility>

/**
 * @file Prop.hpp
 * @brief Macros for simple member-backed read-write properties.
 *
 * C++ has no counterpart of C# auto-properties. A property @c Name becomes a
 * private field @c Name_ with the accessors @c getNameProperty() and
 * @c setNameProperty():
 *
 * @code
 * class Texture {
 *     DDATA(int, Width)            // C#: public int Width { get; set; }
 * };
 *
 * // In the corresponding .cpp file:
 * IDATA(int, Width, Texture)
 * @endcode
 *
 * @warning DDATA changes the access of the members declared after it to public.
 */

/** @brief Declares a read-write property and its backing field. */
#define DDATA(type, name) \
    private: type name##_; \
    public: \
    [[nodiscard]] const type& get##name##Property() const; \
    void set##name##Property(const type& v); \
    void set##name##Property(type&& v);

/** @brief Implements a property declared with DDATA. */
#define IDATA(type, name, clazz) \
    const type& clazz::get##name##Property() const { return name##_; } \
    void clazz::set##name##Property(const type& v) { name##_ = v; } \
    void clazz::set##name##Property(type&& v) { name##_ = std::move(v); }
