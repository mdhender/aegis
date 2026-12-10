//
// aegis - project change supervisor
// Copyright (C) 2004-2006, 2008, 2014 Peter Miller
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see
// <http://www.gnu.org/licenses/>.
//

#include <libaegis/change/identifi_sub.h>
#include <libaegis/change.h>
#include <libaegis/project/file/roll_forward.h>
#include <common/trace.h>


change_identifier_subset::~change_identifier_subset()
{
    trace(("change_identifier_subset::~change_identifier_subset()\n{\n"));
    if (historian_p)
    {
        delete historian_p;
        historian_p = 0;
    }
    cp.reset();
    trace(("}\n"));
}


change_identifier_subset::change_identifier_subset(
    project_identifier_subset &arg
) :
    pid(arg),
    baseline(false),
    devdir(false),
    change_number(0),
    delta_date(NO_TIME_SET),
    delta_number(-1),
    cp(),
    create_new_change_set_flag(false),
    historian_p(0)
{
    trace(("change_identifier_subset::change_identifier_subset()\n"));
}


// vim: set ts=8 sw=4 et :
