//
// aegis - project change supervisor
// Copyright (C) 2000, 2002-2008, 2012, 2014 Peter Miller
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


nstring
change::top_path_get(bool resolve)
{
    nstring result;
    //
    // To cope with automounters, directories are stored as given,
    // or are derived from the home directory in the passwd file.
    // Within aegis, pathnames have their symbolic links resolved,
    // and any comparison of paths is done on this "system idea"
    // of the pathname.
    //
    trace(("change::top_path_get(this = %p)\n{\n", this));
    assert(reference_count >= 1);
    if (!top_path_unresolved)
    {
        cstate_ty *csdp = cstate_get();
        string_ty *dir = csdp->development_directory;
        if (!dir)
            change_fatal(this, 0, i18n("no dev dir"));
        if (dir->str_text[0] == '/')
            top_path_unresolved = str_copy(dir);
        else
        {
            top_path_unresolved =
                os_path_cat(project_Home_path_get(pp), dir);
        }
    }
    if (!resolve)
        result = nstring(top_path_unresolved);
    else
    {
        if (!top_path_resolved)
        {
            change_become(this);
            top_path_resolved = os_pathname(top_path_unresolved, 1);
            change_become_undo(this);
        }
        result = nstring(top_path_resolved);
    }
    trace(("result = %s\n", result.quote_c().c_str()));
    trace(("}\n"));
    return result;
}


// vim: set ts=8 sw=4 et :
