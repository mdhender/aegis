//
// aegis - project change supervisor
// Copyright (C) 1999, 2002-2008, 2012, 2014 Peter Miller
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

#include <common/ac/assert.h>

#include <common/trace.h>
#include <libaegis/change.h>


void
change::bind_new(void)
{
    trace(("change::bind_new(this = %p)\n{\n", this));
    assert(!cstate_data);
    cstate_is_a_new_file = true;
    cstate_data = (cstate_ty *)cstate_type.alloc();
    fstate_is_a_new_file = true;
    fstate_data = (fstate_ty *)fstate_type.alloc();
    cstate_improve(cstate_data);
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
