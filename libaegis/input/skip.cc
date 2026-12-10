//
// aegis - project change supervisor
// Copyright (C) 2002-2006, 2008, 2014 Peter Miller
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
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//

#include <libaegis/input.h>


void
input::skip(size_t size)
{
    while (size > 0)
    {
        size_t nbytes = size;
        char throw_me_away[1024];
        if (nbytes > sizeof(throw_me_away))
            nbytes = sizeof(throw_me_away);
        read_strictest(throw_me_away, nbytes);
        size -= nbytes;
    }
}


// vim: set ts=8 sw=4 et :
