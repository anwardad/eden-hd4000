// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

module;

#if defined(YUZU_LEGACY)
// Match unordered_map.ixx: use the non-SIMD container for Clang's legacy
// x86-64 module build, while retaining flat sets for normal build targets.
#include <boost/unordered/unordered_set.hpp>
#else
#include <boost/unordered/unordered_flat_set.hpp>
#endif

export module common.container:set;

export namespace Common {

template <class Key, class Hash = std::hash<Key>, class Pred = std::equal_to<Key>,
          class Allocator = std::allocator<Key>>
#if defined(YUZU_LEGACY)
using unordered_set = boost::unordered::unordered_set<Key, Hash, Pred, Allocator>;
#else
using unordered_set = boost::unordered::unordered_flat_set<Key, Hash, Pred, Allocator>;
#endif

}
