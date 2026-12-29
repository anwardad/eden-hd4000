// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

module;

#include <boost/unordered/unordered_map.hpp>

export module common.container:map;

export namespace Common {

template <class Key, class T, class Hash = std::hash<Key>, class Pred = std::equal_to<Key>,
          class Allocator = std::allocator<std::pair<const Key, T>>>
// Use Boost's node-based container here. The flat container's SSE2 metadata
// implementation is not compatible with the Clang 19 module build used by
// the legacy x86-64 target.
using unordered_map = boost::unordered::unordered_map<Key, T, Hash, Pred, Allocator>;

using boost::unordered_multimap;
using boost::unordered::erase_if;

}
