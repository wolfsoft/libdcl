/*
 *  $Id$
 *
 *  ===========================================================================
 *
 *  - Information -
 *  ===========================================================================
 *  Copyright (C) 2009-2024 Dennis Prochko  <dennis.prochko@gmail.com>
 *
 *  ===========================================================================
 *
 *  This file is part of libdcl.
 *
 *  libdcl is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  libdcl is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with libdcl; see the file COPYING.  If not, write to
 *  the Free Software Foundation, Inc., 51 Franklin Street,
 *  Fifth Floor, Boston, MA 02110-1301 USA
 *
 *  ===========================================================================
 */

// delegate.h - C++11 callable wrappers.
//
// Historically this header vendored the FastDelegate library (~2000 lines of
// hand-rolled type erasure built on union/horrible_cast tricks) to emulate
// std::function before C++11.  Since the project now targets C++11 and later,
// the whole machinery is replaced by the standard library callable:
//
//   - delegateN<P1, ..., Pn, R> is an alias for std::function<R(P1, ..., Pn)>.
//     The argument order is preserved (parameters first, return type last) so
//     existing typedefs such as
//         typedef delegate1<cmdline_parameter&, bool> cmdline_parameter_handler;
//     keep compiling unchanged.
//
//   - create_delegate(obj, &Class::method) builds a std::function that invokes
//     the bound (possibly const) member function.  A single variadic template
//     replaces the former per-arity overloads.
//
// std::function is copy-constructible, assignable and contextually convertible
// to bool, so all existing empty-checks such as "if (handler)" keep working.

#ifndef _DELEGATE_H_
#define _DELEGATE_H_

#include <functional>

namespace dbp {

// Arity-parameterised callable aliases.  Parameters first, return type last,
// matching the historical FastDelegate template signature.
template <class R>
using delegate0 = std::function<R()>;

template <class P1, class R>
using delegate1 = std::function<R(P1)>;

template <class P1, class P2, class R>
using delegate2 = std::function<R(P1, P2)>;

template <class P1, class P2, class P3, class R>
using delegate3 = std::function<R(P1, P2, P3)>;

template <class P1, class P2, class P3, class P4, class R>
using delegate4 = std::function<R(P1, P2, P3, P4)>;

template <class P1, class P2, class P3, class P4, class P5, class R>
using delegate5 = std::function<R(P1, P2, P3, P4, P5)>;

template <class P1, class P2, class P3, class P4, class P5, class P6, class R>
using delegate6 = std::function<R(P1, P2, P3, P4, P5, P6)>;

template <class P1, class P2, class P3, class P4, class P5, class P6, class P7, class R>
using delegate7 = std::function<R(P1, P2, P3, P4, P5, P6, P7)>;

template <class P1, class P2, class P3, class P4, class P5, class P6, class P7, class P8, class R>
using delegate8 = std::function<R(P1, P2, P3, P4, P5, P6, P7, P8)>;

// Build a std::function that invokes a bound (non-const) member function.
template <class X, class Y, class R, class... P>
std::function<R(P...)> create_delegate(Y *x, R (X::*func)(P...)) {
    return [x, func](P... args) -> R { return (x->*func)(args...); };
}

// Build a std::function that invokes a bound const member function.
template <class X, class Y, class R, class... P>
std::function<R(P...)> create_delegate(Y *x, R (X::*func)(P...) const) {
    return [x, func](P... args) -> R { return (x->*func)(args...); };
}

} // namespace dbp

#endif // !_DELEGATE_H_
