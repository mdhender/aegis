//
// aegis - project change supervisor
// Copyright (C) 2014 Peter Miller
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 3 of the License, or (at
// your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
// General Public License for more details.
//
// You should have received a copy of the GNU General Public License along
// with this program. If not, see <http://www.gnu.org/licenses/>.
//

#include <common/nstring.h>
#include <common/wstring.h>
#include <common/wstr.h>


nstring::nstring(const wstring &rhs) :
    ref(get_empty_ref())
{
    char *buffer = 0;
    size_t buffer_size = 0;
    wstr_to_mbs(rhs.get_ref(), &buffer, &buffer_size);

    //
    // set the referenced string_ty from the buffer
    //
    str_free(ref);
    ref = str_n_from_c(buffer, buffer_size);
}


// vim: set ts=8 sw=4 et :
