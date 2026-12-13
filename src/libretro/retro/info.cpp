/*
Copyright 2023 Jesse Talavera-Greenberg

    melonDS DS is free software: you can redistribute it and/or modify it under
    the terms of the GNU General Public License as published by the Free
    Software Foundation, either version 3 of the License, or (at your option)
    any later version.

    melonDS DS is distributed in the hope that it will be useful, but WITHOUT ANY
    WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
    FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along
    with melonDS DS. If not, see http://www.gnu.org/licenses/.
*/

#include "info.hpp"

#include <cstring>
#include <libretro.h>

#include "environment.hpp"

// 游典: a 512 MB game (黑2 / 白2) was in memory three times, the frontend's, this one and the cart's: 1.7 GB, thirteen
// seconds to open on a handheld of 4 GB. The frontend says when its data stays as it is.
static const std::byte* PersistentData(const retro_game_info& info) noexcept {
    const retro_game_info_ext* ext = nullptr;
    if (!info.data || !info.size || !info.path || !retro::environment(RETRO_ENVIRONMENT_GET_GAME_INFO_EXT, &ext) || !ext)
        return nullptr;
    bool same = ext->persistent_data && !ext->file_in_archive && ext->data == info.data && ext->size == info.size;
    return same ? static_cast<const std::byte*>(info.data) : nullptr;
}

retro::GameInfo::GameInfo(const retro_game_info& info) noexcept :
    _path(info.path ? info.path : ""),
    _kept(PersistentData(info)),
    _data(!_kept && info.data && info.size ? std::make_unique<std::byte[]>(info.size) : nullptr),
    _size(info.size),
    _meta(info.meta ? info.meta : "")
{
    if (_data) {
        memcpy(_data.get(), info.data, info.size);
    }
}

