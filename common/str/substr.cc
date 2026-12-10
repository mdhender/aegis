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

#include <common/ac/assert.h>

#include <common/str.h>


string_ty *
string_ty::substr(size_t start, size_t length)
    const
{
    if (start > str_length)
        return str_from_c("");
    if (length == 0)
        return str_from_c("");
    size_t nbytes = length;
    if (start + nbytes > str_length)
        nbytes = str_length - start;
    assert(start + nbytes <= str_length);
    return str_n_from_c(str_text + start, nbytes);
}


// vim: set ts=8 sw=4 et :
