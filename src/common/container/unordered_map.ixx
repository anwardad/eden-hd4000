// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

module;

#if defined(YUZU_LEGACY)
// The Clang 19 C++ module build for the legacy x86-64 target cannot reliably
// instantiate Boost 1.92's flat-map SIMD implementation. Use the compatible
// node-based container only for this build configuration.
#include <boost/unordered/unordered_map.hpp>
#else
#include <boost/unordered/unordered_flat_map.hpp>
#endif
#include <boost/unordered/unordered_map.hpp>

export module common.container:map;

export namespace Common {

template <class Key, class T, class Hash = std::hash<Key>, class Pred = std::equal_to<Key>,
          class Allocator = std::allocator<std::pair<const Key, T>>>
#if defined(YUZU_LEGACY)
using unordered_map = boost::unordered::unordered_map<Key, T, Hash, Pred, Allocator>;
#else
using unordered_map = boost::unordered::unordered_flat_map<Key, T, Hash, Pred, Allocator>;
#endif

using boost::unordered_multimap;
using boost::unordered::erase_if;

}
