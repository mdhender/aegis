//
// aegis - project change supervisor
// Copyright (C) 1999-2002, 2004-2009, 2012, 2014 Peter Miller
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
#include <libaegis/change/branch.h>


string_ty *
change::development_directory_get(bool resolve)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("this = %p\n", this));
    nstring result;

    if (!resolve)
    {
        if (!development_directory_unresolved)
        {
            nstring top = top_path_get(false);
            nstring tmp = top;
            if (was_a_branch())
                tmp += "/baseline";
            development_directory_unresolved = tmp;
        }

        result = development_directory_unresolved;
    }
    else
    {
        if (!development_directory_resolved)
        {
            nstring top = top_path_get(true);
            nstring tmp = top;
            if (was_a_branch())
                tmp += "/baseline";
            development_directory_resolved = tmp;
        }

        result = development_directory_resolved;
    }

    trace_string(result);
    trace(("}\n"));

    //
    // We return a copy of the string_ty* so the result can be freed.  This
    // is to make the handling of strings more uniform.
    //
    return result.get_ref_copy();
}


// vim: set ts=8 sw=4 et :
