//
//      aegis - project change supervisor
//      Copyright (C) 1999, 2002-2008, 2012, 2014 Peter Miller
//
//      This program is free software; you can redistribute it and/or modify
//      it under the terms of the GNU General Public License as published by
//      the Free Software Foundation; either version 3 of the License, or
//      (at your option) any later version.
//
//      This program is distributed in the hope that it will be useful,
//      but WITHOUT ANY WARRANTY; without even the implied warranty of
//      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//      GNU General Public License for more details.
//
//      You should have received a copy of the GNU General Public License
//      along with this program. If not, see
//      <http://www.gnu.org/licenses/>.
//

#include <common/ac/assert.h>

#include <common/trace.h>
#include <libaegis/arglex2.h>
#include <libaegis/change.h>
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/sub.h>


void
change::integration_directory_set(string_ty *path)
{
    integration_directory_set(nstring(path));
}


void
change::integration_directory_set(const nstring &path)
{
    trace(("%s\n{\n", __PRETTY_FUCTION__));
    trace(("this = %p\n". this));
    trace_string(path);

    //
    // To cope with automounters, directories are stored as given,
    // or are derived from the home directory in the passwd file.
    // Within aegis, pathnames have their symbolic links resolved,
    // and any comparison of paths is done on this "system idea"
    // of the pathname.
    //
    assert(valid());
    if (integration_directory_resolved.size())
    {
        sub_context_ty sc;
        sc.var_set_charstar("Name", arglex_token_name(arglex_token_directory));
        fatal_intl(&sc, i18n("duplicate $name option"));
        // NOTREACHED
    }
    integration_directory_unresolved = path;
    change_become(this);
    integration_directory_resolved = os_pathname(path, true);
    change_become_undo(this);

    cstate_ty *csdp = cstate_get();
    if (!csdp->integration_directory)
    {
        nstring h(project_Home_path_get(project_get()));
        nstring dir = os_below_dir(h, path);
        if (dir.empty())
            dir = path;
        csdp->integration_directory = dir.get_ref_copy();
    }
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
