//
// aegis - project change supervisor
// Copyright (C) 1999, 2000, 2002-2008, 2011, 2012, 2014 Peter Miller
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
#include <libaegis/change/file.h>
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/project/file.h>


nstring
change::file_source(const nstring &file_name)
{
    //
    // For changes which are not somewhere between `being developed'
    // and `being integrated' look in the project only.
    //
    trace(("change_file_source(this = %p, file_name = \"%s\")\n{\n",
        this, file_name.c_str()));
    cstate_ty *csdp = cstate_get();
    if
    (
        csdp->state == cstate_state_awaiting_development
    ||
        csdp->state == cstate_state_completed
    )
        goto projfile;

    //
    // see if the file is in the change
    //
    {
        fstate_src_ty *src = file_find(nstring(file_name), view_path_first);
        if (src && !src->about_to_be_copied_by)
        {
            nstring result = file_path(file_name);
            assert(!result.empty());
            trace(("return \"%s\";\n", result.c_str()));
            trace(("}\n"));
            return result;
        }
    }

    //
    // If the change is being integrated, and the file would be in
    // the branch's baseline, then the path to it is in the
    // integration directory.
    //
    if (csdp->state == cstate_state_being_integrated)
    {
        change::pointer pcp = project_get()->change_get();
        fstate_src_ty *src = pcp->file_find(file_name, view_path_first);
        if (src && !src->about_to_be_copied_by)
        {
            nstring id(integration_directory_get(false));
            assert(!id.empty());
            nstring result = os_path_cat(id, file_name);
            assert(!result.empty());
            trace(("return \"%s\";\n", result.c_str()));
            trace(("}\n"));
            return result;
        }
    }

    //
    // see if the file is in the project
    //
    projfile:
    if (project_get()->file_find(file_name, view_path_simple))
    {
        nstring result = project_file_path(project_get(), file_name);
        assert(!result.empty());
        trace(("return \"%s\";\n", result.c_str()));
        trace(("}\n"));
        return result;
    }

    //
    // no such file
    //
    trace(("return NULL;\n"));
    trace(("}\n"));
    return nstring();
}


// vim: set ts=8 sw=4 et :
