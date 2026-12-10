//
// aegis - project change supervisor
// Copyright (C) 1999, 2000, 2002-2009, 2012, 2014 Peter Miller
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
#include <libaegis/arglex2.h>
#include <libaegis/change.h>
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/sub.h>


void
change::development_directory_set(string_ty *filename)
{
    development_directory_set(nstring(filename));
}


void
change::development_directory_set(const nstring &filename)
{
    trace(("%s\n{\n", __PRETTY_FUNCTION__));
    trace(("this = %p\n", this));
    trace_string(filename);

    //
    // To cope with automounters, directories are stored as given,
    // or are derived from the home directory in the passwd file.
    // Within aegis, pathnames have their symbolic links resolved,
    // and any comparison of paths is done on this "system idea"
    // of the pathname.
    //
    // cp->development_directory is resolved
    // cstate_data->development_directory is unresolved
    //

    // may only be applied to non-branches
    // assert(!cp->was_a_branch());
    assert(valid());
    if (development_directory_unresolved.size())
    {
        sub_context_ty sc;
        sc.var_set_charstar("Name", arglex_token_name(arglex_token_directory));
        fatal_intl(&sc, i18n("duplicate $name option"));
        // NOTREACHED
    }
    assert(filename[0] == '/');
    top_path_unresolved = filename.get_ref_copy();
    top_path_resolved = 0;
    development_directory_unresolved.clear();
    development_directory_resolved.clear();

    //
    // Now set the change appropriately.
    //
    cstate_ty *csdp = cstate_get();
    if (!csdp->development_directory)
    {
        nstring h(project_Home_path_get(project_get()));
        nstring dir = os_below_dir(h, filename);
        if (dir.empty())
            csdp->development_directory = filename.get_ref_copy();
        else
        {
            dir = ".";
            csdp->development_directory = dir.get_ref_copy();
        }
    }
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
