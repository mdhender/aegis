//
// aegis - project change supervisor
// Copyright (C) 2004-2008, 2012, 2013 Peter Miller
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

#include <libaegis/change/file.h>
#include <libaegis/project/file.h>
#include <common/trace.h>


string_ty *
change::file_version_path(fstate_src_ty *src, bool &unlink_flag)
{
    trace(("change::file_version_path(this = %p, src = %p)\n{\n", this, src));
    fstate_src_trace(src);
    if (!bogus)
    {
        switch (cstate_get()->state)
        {
        case cstate_state_awaiting_development:
            break;

        case cstate_state_being_developed:
        case cstate_state_awaiting_review:
        case cstate_state_being_reviewed:
        case cstate_state_awaiting_integration:
        case cstate_state_being_integrated:
            trace(("looking in change...\n"));
            if (file_find(nstring(src->file_name), view_path_first))
            {
                // Note: it could be transparent.
                string_ty *rslt = file_path(src->file_name);
                if (rslt)
                {
                    unlink_flag = false;
                    trace(("return %p;\n", rslt));
                    trace(("}\n"));
                    return rslt;
                }
            }
            break;

        case cstate_state_completed:
            break;
        }
    }
    trace(("looking in project...\n"));
    string_ty *rslt = pp->file_version_path(src, unlink_flag);
    trace(("return %p;\n", rslt));
    trace(("}\n"));
    return rslt;
}

// vim: set ts=8 sw=4 et :
