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
#include <libaegis/change.h>
#include <libaegis/os.h>
#include <libaegis/sub.h>


nstring
change::logfile_get(void)
{
    trace(("%s\n{\n", __PRETTY_FUNCTION__));
    trace(("this = %p\n", this));
    if (logfile.empty())
    {
        cstate_ty *csdp = cstate_get();
        nstring s1;
        switch (csdp->state)
        {
            case cstate_state_awaiting_development:
            case cstate_state_awaiting_review:
            case cstate_state_being_reviewed:
            case cstate_state_awaiting_integration:
            case cstate_state_completed:
#ifndef DEBUG
            default:
#endif
                change_fatal(change::pointer(), NULL, i18n("no log file"));

            case cstate_state_being_integrated:
                s1 = nstring(integration_directory_get(false));
                break;

            case cstate_state_being_developed:
                s1 = nstring(development_directory_get(false));
                break;
        }
        assert(!!s1);
        logfile = os_path_cat(s1, logfile_basename());
    }
    trace_string(logfile);
    trace(("}\n"));
    return logfile;
}


// vim: set ts=8 sw=4 et :
