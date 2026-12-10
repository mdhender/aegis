//
// aegis - project change supervisor
// Copyright (C) 1999, 2002-2008, 2011, 2012, 2014 Peter Miller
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
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/sub.h>


string_ty *
change::integration_directory_get(bool resolve)
{
    //
    // To cope with automounters, directories are stored as given,
    // or are derived from the home directory in the passwd file.
    // Within aegis, pathnames have their symbolic links resolved,
    // and any comparison of paths is done on this "system idea"
    // of the pathname.
    //
    trace(("change_integration_directory_get()\n{\n"));
    assert(reference_count >= 1);
    nstring result;
    if (integration_directory_unresolved.empty())
    {
        nstring dir(cstate_get()->integration_directory);
        if (dir.empty())
            change_fatal(this, 0, i18n("no int dir"));
        if (dir[0] == '/')
            integration_directory_unresolved = dir;
        else
        {
            integration_directory_unresolved =
                os_path_cat(nstring(project_Home_path_get(pp)), dir);
        }
    }
    if (!resolve)
        result = integration_directory_unresolved;
    else
    {
        if (integration_directory_resolved.empty())
        {
            change_become(this);
            integration_directory_resolved =
                os_pathname(integration_directory_unresolved, true);
            change_become_undo(this);
        }
        result = integration_directory_resolved;
    }
    trace_string(result);
    trace(("}\n"));
    return result.get_ref_copy();
}


// vim: set ts=8 sw=4 et :
